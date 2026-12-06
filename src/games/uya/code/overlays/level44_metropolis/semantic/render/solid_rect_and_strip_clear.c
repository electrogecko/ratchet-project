/* Render solid-rectangle and screen-strip clear packets (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderRectQword {
    unsigned long long lo;
    unsigned long long hi;
} RenderRectQword;

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern RenderRectQword g_renderSolidRectTemplateA_Metropolis;            /* 0x2445a0 */
extern RenderRectQword g_renderSolidRectTemplateB_Metropolis;            /* 0x2445b0 */
extern int g_renderScreenXOffset_Metropolis;                             /* 0x240490 */
extern int g_renderScreenYOffset_Metropolis;                             /* 0x240494 */
extern void vaVU0_addGSRegister_Metropolis(
    int reg, unsigned long long value);                                  /* 0x4c1548 */

#define SOLID_RECT_DEPTH 0x00FFFFF000000000ULL

/* renderDrawSolidRect  484 bytes / 121 instructions
 * contract : (top,bottom,left,right,rgba) -> void; emits a fixed-state four-corner solid rectangle
 * confidence: high -- five-register ABI, true axis order, two qword templates/halfword patches, payload layout, and all cursor publications are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra omitted rgba in `$t0`; cursor and unmasked packed coordinates are trusted
 *
 * ## THE FIRST ARGUMENT PAIR IS Y; THE SECOND IS X
 *
 * Ghidra's unnamed four-argument view concealed both axis order and color. Coordinates are emitted
 * `(left,top)`, `(right,top)`, `(left,bottom)`, `(right,bottom)`, scaled by 16 and biased by the
 * corresponding screen offset and -8. No lane is masked before ORing depth 0xfffff000000000.
 *
 * The packet contains a five-qword tag, template A patched to halfword 0x8001, command 0x144 plus
 * rgba, template B patched to 0x8004, then four XYZ words. Retail repeatedly reloads and publishes
 * cursor 0x249150 between these sections rather than retaining one local pointer.
 */
void renderDrawSolidRect_Metropolis(
    int top, int bottom, int left, int right, unsigned long long rgba)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    RenderRectQword templateA = g_renderSolidRectTemplateA_Metropolis;
    RenderRectQword templateB = g_renderSolidRectTemplateB_Metropolis;
    unsigned long long *coordinates;
    long long x0 = left * 16 + g_renderScreenXOffset_Metropolis - 8;
    long long x1 = right * 16 + g_renderScreenXOffset_Metropolis - 8;
    long long y0 = top * 16 + g_renderScreenYOffset_Metropolis - 8;
    long long y1 = bottom * 16 + g_renderScreenYOffset_Metropolis - 8;

    packet[0] = 0x10000005;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000005;
    templateA.lo = (templateA.lo & ~0xFFFFULL) | 0x8001;
    *(RenderRectQword *)(packet + 4) = templateA;
    *(unsigned long long *)(packet + 8) = 0x144;
    *(unsigned long long *)(packet + 10) = rgba;
    templateB.lo = (templateB.lo & ~0xFFFFULL) | 0x8004;
    *(RenderRectQword *)(packet + 12) = templateB;

    coordinates = (unsigned long long *)(packet + 16);
    coordinates[0] = x0 | (y0 << 16) | SOLID_RECT_DEPTH;
    coordinates[1] = x1 | (y0 << 16) | SOLID_RECT_DEPTH;
    coordinates[2] = x0 | (y1 << 16) | SOLID_RECT_DEPTH;
    coordinates[3] = x1 | (y1 << 16) | SOLID_RECT_DEPTH;
    g_renderGifPacketCursor_Metropolis = packet + 24;
}

/* renderEmitScreenStripClearPacket  432 bytes / 108 instructions
 * contract : (halfWidth,halfHeight) -> void; emits a fixed clear-state block plus one 32-pixel strip pair per width chunk
 * confidence: high -- truncating strip count, all fixed 64-bit lanes, signed coordinate math, loop stride, tag count, and cursor formula are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative dimensions are accepted; sufficiently negative strip count moves the cursor backward
 *
 * Strip count is signed truncation toward zero of `halfWidth / 32`, implemented as
 * `(halfWidth >= 0 ? halfWidth : halfWidth + 31) >> 5`. The base packet is emitted even when count
 * is nonpositive. Each positive strip adds two packed vertices spanning 0x200 GS subpixels; X starts
 * at `0x8000 - halfWidth*8`, while Y spans `0x8000 - halfHeight*8` to
 * `0x7ff0 + halfHeight*8`.
 *
 * Both tag words receive raw `stripCount + 5`. Final cursor movement from the post-tag cursor is
 * `stripCount*16 + 80`; a count below -5 therefore publishes an address before the original tag.
 */
void renderEmitScreenStripClearPacket_Metropolis(int halfWidth, int halfHeight)
{
    int stripCount = (halfWidth >= 0 ? halfWidth : halfWidth + 31) >> 5;
    unsigned int *packet;
    unsigned long long *payload;
    int i;

    vaVU0_addGSRegister_Metropolis(0x42, 0x000080000000004AULL);
    packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x10000000 | (stripCount + 5);
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000000 | (stripCount + 5);
    payload = (unsigned long long *)(packet + 4);
    payload[0] = 0x1000000000000001ULL;
    payload[1] = 0x000000000000000EULL;
    payload[2] = 0x0000000000032003ULL;
    payload[3] = 0x0000000000000047ULL;
    payload[4] = 0x2400000000000001ULL;
    payload[5] = 0x0000000000000010ULL;
    payload[6] = 0x0000000000000146ULL;
    payload[7] = 0x0000000080008080ULL;
    payload[8] = 0x2400000000008000ULL | stripCount;
    payload[9] = 0x0000000000000044ULL;

    for (i = 0; i < stripCount; ++i) {
        long long x0 = -halfWidth * 8 + 0x8000 + i * 0x200;
        long long x1 = -halfWidth * 8 + 0x8200 + i * 0x200;
        long long y0 = -halfHeight * 8 + 0x8000;
        long long y1 = halfHeight * 8 + 0x7FF0;

        payload[10 + i * 2] = x0 | (y0 << 16);
        payload[11 + i * 2] = x1 | (y1 << 16);
    }
    g_renderGifPacketCursor_Metropolis =
        (unsigned int *)((unsigned char *)(packet + 4) + stripCount * 16 + 80);
}
