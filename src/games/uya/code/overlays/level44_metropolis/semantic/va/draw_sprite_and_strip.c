/* Sprite quad emission, strip packet setup, and the fast strip builder
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void matrixInitScaled4x4_Metropolis(unsigned int scale, void *m);
extern void matrixMultiply4x4_Metropolis(void *dst, const void *a, const void *b);
extern void vecScale_Metropolis(float k, float *dst, const float *src);
extern void gfxEmitFrameDmaRefTag_Metropolis(int addr, unsigned int size);
extern void gfxStripFinalise_Metropolis(void);   /* 0x4c1848 */

extern unsigned int *g_gifPacketCursor;   /* 0x249150 */
extern int g_viewportOriginX;             /* 0x240490 */
extern int g_viewportOriginY;             /* 0x240494 */
extern int g_stripDmaStamp;               /* 0x2481d8 */
extern unsigned char g_spriteTemplate[];  /* 0x2445c0, one quad */
extern unsigned char g_stripHeader0[];    /* 0x3b94e0, five quads */
extern unsigned char g_stripHeader1[];    /* 0x244de0, one quad */
extern unsigned char g_stripHeader2[];    /* 0x244e00, one quad */
extern unsigned char g_stripHeader3[];    /* 0x244e20, one quad */

/* vaDrawSprite  107 instructions
 * contract : (float x0, float w, int u0, int v0, int uw, int vh,
 *             unsigned long long uvA, unsigned long long uvB,
 *             float y0, float h) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `$t0`/`$t1` carry two quad-shaped values copied straight into the packet; their
 *            content is not established here
 *
 * ## SCREEN COORDINATES ARE SUBPIXEL AND BIASED BY -8
 *
 * Every corner is `round(coord * 16.0) + viewportOrigin - 8`. The `* 16` is the GS's
 * 1/16-pixel grid (the same convention `vaWorldSpaceToScreenSpace` produces, batch 85) and the
 * `-8` is a half-pixel shift in that grid -- so the quad is centred on pixel boundaries rather
 * than corners.
 *
 * ## THE FOUR CORNERS ARE BUILT FROM TWO X'S AND TWO Y'S, EACH USED TWICE
 *
 * `uVar12`/`uVar13` are the two x values and `uVar10`/`uVar11` the two y values, pre-shifted
 * into the high half. The four vertex words are then the four combinations, each OR-ed with
 * `0xfffff000000000` -- a constant z of all-ones.
 *
 * ## The UV rectangle is assembled with shifts, not multiplies
 *
 * `v * 0x100000 + u * 0x10` packs the two into one word at fixed bit positions. The width and
 * height are added to the origin *before* packing, so the caller passes extents rather than a
 * second corner.
 *
 * ## The cursor is advanced three times, in two different units
 *
 * `+= 4`, `+= 4`, then `+= 0x18` -- the first two are quad steps around the two template
 * copies and the last covers the twelve vertex quadwords. Three separate advances rather than
 * one at the end.
 */
void vaDrawSprite_Metropolis(float x0, float w, int u0, int v0, int uw, int vh,
                             unsigned long long uvA, unsigned long long uvB,
                             float y0, float h)
{
    unsigned int *base;
    int originX = g_viewportOriginX;
    int originY = g_viewportOriginY;
    unsigned long long x0s;
    unsigned long long x1s;
    unsigned long long y0s;
    unsigned long long y1s;
    int uEnd = (u0 + uw) * 0x10;
    int vEnd = (v0 + vh) * 0x100000;

    g_gifPacketCursor[0] = 0x10000007;
    g_gifPacketCursor[1] = 0;
    g_gifPacketCursor[2] = 0;
    g_gifPacketCursor[3] = 0x50000007;

    y1s = (unsigned long long)(int)((int)((y0 + h) * 16.0f) + originY - 8) << 0x10;
    y0s = (unsigned long long)(int)((int)(y0 * 16.0f) + originY - 8) << 0x10;
    x1s = (unsigned long long)(unsigned int)((int)((x0 + w) * 16.0f) + originX - 8);
    x0s = (unsigned long long)(unsigned int)((int)(x0 * 16.0f) + originX - 8);

    *(long long *)(g_gifPacketCursor + 4) = *(long long *)g_spriteTemplate;
    *(long long *)(g_gifPacketCursor + 6) = *(long long *)(g_spriteTemplate + 8);
    g_gifPacketCursor = g_gifPacketCursor + 4;

    base = g_gifPacketCursor;
    *(unsigned long long *)(base + 4) = uvB;
    g_gifPacketCursor = g_gifPacketCursor + 4;

    *(unsigned long long *)(base + 6) = 0x154;
    *(unsigned long long *)(base + 8) = uvA;
    *(long long *)(base + 10) = (long long)(v0 * 0x100000 + u0 * 0x10);
    *(unsigned long long *)(base + 12) = x0s | y0s | 0xFFFFF000000000ULL;
    *(long long *)(base + 14) = (long long)(v0 * 0x100000 + uEnd);
    *(unsigned long long *)(base + 16) = x1s | y0s | 0xFFFFF000000000ULL;
    *(long long *)(base + 18) = (long long)(vEnd + u0 * 0x10);
    *(unsigned long long *)(base + 20) = x0s | y1s | 0xFFFFF000000000ULL;
    *(long long *)(base + 22) = (long long)(vEnd + uEnd);
    *(unsigned long long *)(base + 24) = x1s | y1s | 0xFFFFF000000000ULL;
    *(unsigned long long *)(base + 26) = 0;

    g_gifPacketCursor = g_gifPacketCursor + 0x18;
}

/* vaDrawStripInit  143 instructions
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the trailing register block is copied verbatim from globals; the meaning of the
 *            individual words is not established here
 *
 * Emits the per-strip VU program header and both transform matrices.
 *
 * ## THE DMA REFERENCE TAG IS EMITTED AT MOST ONCE PER VALUE OF A STAMP
 *
 * `if (g_stripDmaStamp != 8) { gfxEmitFrameDmaRefTag(...); g_stripDmaStamp = 8; }` -- the
 * guard and the value it writes are the same constant, so this is a one-shot latch keyed on
 * `8`. Something else must reset it, presumably per frame.
 *
 * ## BOTH MATRICES ARE PATCHED IN THE SAME COMPONENT AFTER MULTIPLICATION
 *
 * `puVar1[0x16] += g_depthBias` and `puVar1[0x26] += g_depthBias` -- element 6 of each 4x4,
 * i.e. the same slot in both. Written directly into the packet rather than into the source
 * matrix, so the bias applies to the emitted copy only.
 *
 * ## The camera translation is scaled by -1024
 *
 * `vecScale(-1024.0, ..., camera)` -- the same 1024 world scale as
 * `vaWorldSpaceToScreenSpace`, negated to build a view translation.
 *
 * ## The packet's own length is back-patched into its first word
 *
 * `*cursor |= ((end - cursor) >> 4) - 1` -- a quadword count minus one, OR-ed into the tag
 * that was written with a zero length field at the top.
 *
 * ## Two adjacent globals receive the identical assembled value
 *
 * `0x241340` and `0x241350` are both set to the same four-halfword pack of
 * `0x259bc0`..`0x259bcc`. The expression is emitted twice rather than stored once and copied.
 */
void vaDrawStripInit_Metropolis(void)
{
    unsigned int *base;
    unsigned int *matrixOut;
    unsigned char view[48];
    float translate[4];

    matrixInitScaled4x4_Metropolis(0x44800000, view);   /* 1024.0f */
    vecScale_Metropolis(-1024.0f, translate, (const float *)0x249FC0);
    translate[3] = 1.0f;

    if (g_stripDmaStamp != 8) {
        gfxEmitFrameDmaRefTag_Metropolis(0x10F500, *(unsigned int *)0x10F4F0);
        g_stripDmaStamp = 8;
    }

    base = g_gifPacketCursor;
    base[0] = 0x10000000;
    base[1] = 0;
    base[2] = 0x11000000;
    base[3] = 0x01000404;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0x6C0C43A4;

    matrixOut = base + 8;
    matrixMultiply4x4_Metropolis(matrixOut, (const void *)0x249EC0, view);
    *(float *)&base[0x16] = *(float *)&base[0x16] + *(float *)0x242620;

    matrixMultiply4x4_Metropolis(base + 0x18, (const void *)0x249F40, view);
    *(float *)&base[0x26] = *(float *)&base[0x26] + *(float *)0x242620;

    base[0x28] = 0x8000;
    base[0x29] = 0x303EC000;
    base[0x2A] = 0x412;
    base[0x2B] = *(unsigned int *)0x259BA0;
    *(long long *)(base + 0x2C) = *(long long *)0x259B10;
    *(long long *)(base + 0x2E) = *(long long *)0x259B18;
    *(long long *)(base + 0x30) = *(long long *)0x259B20;
    *(long long *)(base + 0x32) = *(long long *)0x259B28;
    base[0x34] = *(unsigned int *)0x259BBC;
    base[0x38] = 0x03000000;
    base[0x35] = *(unsigned int *)0x259BB8;
    base[0x39] = 0x020001D2;
    base[0x3A] = 0x15000000;
    base[0x36] = 0;
    base[0x37] = 0;
    base[0x3B] = 0;

    *g_gifPacketCursor |= (unsigned int)(((int)(base + 0x3C) - (int)g_gifPacketCursor) >> 4)
                          - 1;

    *(long long *)0x241340 =
        (long long)*(unsigned short *)0x259BC0
        | ((long long)*(unsigned short *)0x259BC4 << 0x10)
        | ((long long)*(unsigned short *)0x259BC8 << 0x20)
        | ((long long)*(unsigned short *)0x259BCC << 0x30);
    *(long long *)0x241350 =
        (long long)*(unsigned short *)0x259BC0
        | ((long long)*(unsigned short *)0x259BC4 << 0x10)
        | ((long long)*(unsigned short *)0x259BC8 << 0x20)
        | ((long long)*(unsigned short *)0x259BCC << 0x30);

    g_gifPacketCursor = base + 0x3C;
    gfxStripFinalise_Metropolis();
}

/* vaFastDrawStrip  122 instructions
 * contract : (unsigned int count, const unsigned int *positions, const unsigned int *colors,
 *             const unsigned long long *uvs, unsigned int flags) -> void
 * confidence: high
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:addi,trapping-arithmetic:sub; evidence: Trapping arithmetic — NO
 * risks    : the fifth argument arrives in `$t0`
 *
 * Builds a three-array strip packet: UVs, colours, then positions.
 *
 * ## EACH ARRAY IS FOLLOWED BY AN EXPLICIT PAD-TO-16 LOOP
 *
 *     for (; ((uint)p & 0xf) != 0; p += 4) *p = 0;
 *
 * Three times, once after each array. The GIF requires quadword alignment between register
 * descriptors, and the element sizes are 8, 4 and 12 bytes -- none of which divide 16 -- so
 * every array needs a variable-length tail of zeros.
 *
 * The **12-byte** stride for positions is why the third pad can write up to three words.
 *
 * ## THE COUNT IS OR-ED INTO FOUR DIFFERENT HEADERS AT TWO DIFFERENT SHIFTS
 *
 * Once as `count` into the copied five-quad header, and three times as `count << 16` into the
 * three per-array descriptors. One value, two placements, four writes.
 *
 * ## THE LOOPS ARE `do`/`while`, SO A COUNT OF ZERO WRITES ONE ELEMENT
 *
 * All three run their body before testing. A zero count underflows to `0xffffffff` and runs
 * essentially forever; the caller must guarantee a positive count.
 *
 * ## The final descriptor's low byte is computed from one flag bit
 *
 * `(flags & 1) * 2 + 0xc | 0x15000000` -- so bit 0 selects between descriptor lengths 0xc and
 * 0xe, and everything else in the flags word is discarded.
 *
 * ## The packet length is back-patched, as in `vaDrawStripInit`
 *
 * Same `((end - start) >> 4) - 1` OR-ed into the first word.
 */
void vaFastDrawStrip_Metropolis(unsigned int count, const unsigned int *positions,
                                const unsigned int *colors,
                                const unsigned long long *uvs, unsigned int flags)
{
    unsigned char *p;
    unsigned char *start = (unsigned char *)g_gifPacketCursor;
    unsigned int shifted = count << 0x10;
    unsigned int i;
    int n;

    p = start;
    for (n = 5; n != 0; n--) {
        *(long long *)p = *(long long *)(g_stripHeader0 + (5 - n) * 16);
        *(long long *)(p + 8) = *(long long *)(g_stripHeader0 + (5 - n) * 16 + 8);
        p += 16;
    }
    *(unsigned int *)(p - 0x30) |= count;

    *(long long *)p = *(long long *)g_stripHeader1;
    *(long long *)(p + 8) = *(long long *)(g_stripHeader1 + 8);
    *(unsigned int *)(p + 0x0C) |= shifted;
    p += 16;

    i = count;
    do {
        i--;
        *(unsigned long long *)p = *uvs++;
        p += 8;
    } while (i != 0);
    while (((unsigned int)p & 0xF) != 0) {
        *(unsigned int *)p = 0;
        p += 4;
    }

    *(long long *)p = *(long long *)g_stripHeader2;
    *(long long *)(p + 8) = *(long long *)(g_stripHeader2 + 8);
    *(unsigned int *)(p + 0x0C) |= shifted;
    p += 16;

    i = count;
    do {
        i--;
        *(unsigned int *)p = *colors++;
        p += 4;
    } while (i != 0);
    while (((unsigned int)p & 0xF) != 0) {
        *(unsigned int *)p = 0;
        p += 4;
    }

    *(long long *)p = *(long long *)g_stripHeader3;
    *(long long *)(p + 8) = *(long long *)(g_stripHeader3 + 8);
    *(unsigned int *)(p + 0x0C) |= shifted;
    p += 16;

    i = count;
    do {
        i--;
        *(unsigned int *)p = positions[0];
        *(unsigned int *)(p + 4) = positions[1];
        *(unsigned int *)(p + 8) = positions[2];
        positions += 3;
        p += 12;
    } while (i != 0);
    while (((unsigned int)p & 0xF) != 0) {
        *(unsigned int *)p = 0;
        p += 4;
    }

    *(unsigned int *)p = (flags & 1) * 2 + 0xC | 0x15000000;
    *(unsigned int *)(p + 4) = 0x11000000;
    *(unsigned long long *)(p + 8) = 0;
    p += 16;

    *(unsigned int *)start |= ((unsigned int)((int)p - (int)start) >> 4) - 1;
    g_gifPacketCursor = (unsigned int *)p;
}
