/* Recovered HUD texture frame-quad emitter (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern short *g_hudFrameTable;              /* 0x248380 -- pairs of shorts per frame */
extern unsigned char *g_hudTextureEntriesB; /* 0x248384 -- 8-byte entries */
extern unsigned char *g_hudDmaChainCursor;  /* 0x249150 */
extern unsigned int g_hudQuadZ;             /* 0x24836c -- see "IT IS THE Z LANE" */
extern int g_hudOriginX;                    /* 0x240490 */
extern int g_hudOriginY;                    /* 0x240494 */

extern unsigned long long vaGetFrameTex_Metropolis(int frame);   /* 0x45d8f0 */

/* hudTextureDrawFrameQuad_Metropolis  0x45db18  496 bytes / 124 instructions
 * name     : TSV name retained.
 * contract : (int frame, int x, int y, int w, int h, unsigned int color) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the GS register semantics below are read off the bit positions, not from
 *            hardware documentation in this repo. The three 64-bit constants are
 *            transcribed exactly; do not "correct" them.
 *
 * ## `0x24836c` IS THE Z LANE, WHICH CLOSES A QUESTION LEFT OPEN IN BATCH 6
 *
 *     lw    $4,-31892($4)      ; 0x24836c
 *     dsll32 $4,$4,0x0         ; into the upper 32 bits
 *     or    $2,$2,$4
 *     sd    $2,48($18)
 *
 * The word is shifted into bits 32..63 of a doubleword whose low half is the packed
 * XY -- so it is the **Z** component of a vertex, not a colour or a mask.
 * `hudNotifyRenderSlotsAndFade` publishes `0x00fffff0` into it once per frame and ten
 * sites here and in the `Colored`/`Rotated` variants consume it. That file recorded
 * the value as uninterpreted; it can now be named.
 *
 * ## THE COLOUR ARGUMENT SUPPLIES ONLY ALPHA
 *
 *     lui  $3,0x7f / ori $3,$3,0x7f7f      ; 0x007f7f7f
 *     dsll $16,$16,0x18
 *     or   $16,$16,$3
 *
 * The argument is shifted to bits 24..31 and ORed over a fixed `0x7f7f7f`. In an
 * RGBAQ layout that is neutral RGB with the caller's byte as A. Passing a full packed
 * colour here loses everything but its low byte -- and `guiHudIconBehaviorRender`
 * passes four *whole* colour words to the `Colored` variant instead, which is why the
 * two functions exist.
 *
 * ## THE PACKET IS 96 BYTES: A 16-BYTE DMA TAG PLUS FIVE QWORDS
 *
 *   | offset | value |
 *   |---|---|
 *   | +0 | `0x10000005` |
 *   | +4, +8 | 0 |
 *   | +12 | `0x50000005` |
 *   | +16 | `0x7400000000008001` |
 *   | +24 | `0x05353106` |
 *   | +32 | `vaGetFrameTex(frame)` |
 *   | +40 | 342 |
 *   | +48 | `(color << 24) | 0x7f7f7f` |
 *   | +56 | 0 |
 *   | +64 | vertex 0: `Z<<32 | (yTop<<16) | xLeft` |
 *   | +72 | `(texH << 20) + (texW << 4)` |
 *   | +80 | vertex 1: `Z<<32 | (yBottom<<16) | xRight` |
 *   | +88 | 0 |
 *
 * `qwc = 5` in the tag and 80 bytes from `+16` to `+95`; the cursor advances by 16
 * then 80. The five reload-per-store `lui`/`lw` pairs for the cursor appear again --
 * this is the fourth function in the cluster with that shape.
 *
 * ## THE 64-BIT CONSTANTS ALL NEED THE LONG FORM, AND ONE USES `dsll32` WITH sa = 15
 *
 *     dli  $15,0xe800 / dsll32 $15,$15,0xf / ori $15,$15,0x8001
 *
 * `dsll32` shifts by `sa + 32`, so this is `0xe800 << 47 = 0x7400000000000000`, then
 * `| 0x8001`. Reading `dsll32 ...,0xf` as a 15-bit shift gives a value four orders of
 * magnitude wrong. `0x05353106` by contrast fits in 32 bits with its top bit clear and
 * is built `lui`/`ori`.
 *
 * ## THE COORDINATES ARE 4-BIT FIXED POINT WITH A HALF-PIXEL BIAS
 *
 *     sll   $3,$19,0x4         ; y * 16
 *     addu  $3,$3,$5           ; + origin Y
 *     addiu $3,$3,-8           ; - 8, i.e. half of one 1/16 unit
 *     dsll  $3,$3,0x10
 *     or    $2,$2,$3
 *
 * Both vertices, both axes. The `-8` is applied *after* the origin, so it biases the
 * final device coordinate rather than the caller's. The second vertex uses `x + w` and
 * `y + h`, computed before the first vertex's shifts and held across them.
 *
 * The two origin globals are reloaded for the second vertex rather than kept -- four
 * `lui`/`lw` pairs for two globals.
 *
 * ## THE TEXTURE SIZE WORD IS TWO SHIFTED EXPONENT-DERIVED VALUES *ADDED*, NOT ORed
 *
 *     sllv $21,$21,$3          ; 1 << logW
 *     sllv $20,$20,...         ; 1 << logH
 *     sll  $21,$21,0x4 / sll $20,$20,0x14
 *     addu $20,$20,$21
 *
 * `addu`, not `or`. They cannot overlap for any legal exponent, so the result is the
 * same -- but the instruction is not.
 */
void hudTextureDrawFrameQuad_Metropolis(int frame, int x, int y, int w, int h,
                                        unsigned int color)
{
    unsigned char *chain = g_hudDmaChainCursor;
    unsigned char *body;
    unsigned char *entry = g_hudTextureEntriesB + g_hudFrameTable[frame * 2 + 1] * 8;
    int texW = 1 << entry[6];
    int texH = 1 << entry[7];
    int x0, y0, x1, y1;

    *(unsigned int *)(chain + 0) = 0x10000005u;
    *(unsigned int *)(chain + 4) = 0u;
    *(unsigned int *)(chain + 8) = 0u;
    *(unsigned int *)(chain + 12) = 0x50000005u;
    body = chain + 16;
    g_hudDmaChainCursor = body;

    *(unsigned long long *)(chain + 16) = 0x7400000000008001ull;
    *(unsigned long long *)(body + 8) = 0x05353106ull;
    *(unsigned long long *)(body + 16) = vaGetFrameTex_Metropolis(frame);
    *(unsigned long long *)(body + 24) = 342ull;
    *(unsigned long long *)(body + 32) = ((unsigned long long)color << 24) | 0x7f7f7fu;
    *(unsigned long long *)(body + 40) = 0ull;

    x0 = x * 16 + g_hudOriginX - 8;
    y0 = y * 16 + g_hudOriginY - 8;
    x1 = (x + w) * 16 + g_hudOriginX - 8;
    y1 = (y + h) * 16 + g_hudOriginY - 8;

    *(unsigned long long *)(body + 48) =
        ((unsigned long long)g_hudQuadZ << 32) | ((unsigned long long)y0 << 16)
        | (unsigned int)x0;
    *(unsigned long long *)(body + 56) =
        (unsigned long long)((texH << 20) + (texW << 4));      /* addu, not or */
    *(unsigned long long *)(body + 64) =
        ((unsigned long long)g_hudQuadZ << 32) | ((unsigned long long)y1 << 16)
        | (unsigned int)x1;
    *(unsigned long long *)(body + 72) = 0ull;

    g_hudDmaChainCursor = g_hudDmaChainCursor + 80;
}
