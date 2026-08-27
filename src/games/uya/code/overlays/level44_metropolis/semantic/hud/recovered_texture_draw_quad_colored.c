/* Recovered HUD texture frame-quad emitter, per-corner colour variant (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern short *g_hudFrameTable;              /* 0x248380 */
extern unsigned char *g_hudTextureEntriesB; /* 0x248384 */
extern unsigned char *g_hudDmaChainCursor;  /* 0x249150 -- gp+4112 AND absolute */
extern unsigned int g_hudQuadZ;             /* 0x24836c -- the vertex Z lane */
extern int g_hudOriginX;                    /* 0x240490 */
extern int g_hudOriginY;                    /* 0x240494 */
extern unsigned char g_hudQuadGifTemplate[];/* 0x2444b0 -- 16 bytes, copied verbatim */

extern unsigned long long vaGetFrameTex_Metropolis(int frame);   /* 0x45d8f0 */

/* hudTextureDrawFrameQuadColored_Metropolis  0x45dd08  644 bytes / 161 instructions
 * name     : TSV name retained.
 * contract : (int frame, int x, int y, int w, int h, const unsigned int *corners)
 *            -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- `lq` / `sq`
 * risks    : the GS register semantics are read off bit positions. The 16-byte
 *            template at `0x2444b0` is copied without being interpreted.
 *
 * ## IT IS NOT MATCHABLE, AND THE PRE-BATCH TRIAGE MISSED THAT
 *
 *     lq $3,0($12)
 *     sq $3,16($5)
 *
 * `lq`/`sq` are the R5900's 128-bit **integer** load/store. No portable C emits them,
 * so this function can never go byte-exact -- exactly the reason the hand-off records
 * `memClear` as non-matchable.
 *
 * Task 18's pass-2 scan did not look for them. It imported the scanner's `VU` regex,
 * which matches `lqc2`/`sqc2` -- the **COP2** forms -- and those are a different
 * instruction pair. The result was a confident "one hand-written tell in 110" when the
 * true answer is four: this function, `guiEmitAnimDrawPackets`,
 * `guiRenderHudPromptTextLayout`, and the MMI in `guiFixupAnimResourcePointers`.
 *
 * The detector has since been added to `tmp/18-gui-hud/triage.py` and verified the way
 * the brief requires -- by confirming the count moves, 0 to 3 in this backlog and
 * 5822 sites overlay-wide. None of the three had been delivered yet, so no delivered
 * file carries a wrong `matchable:` line.
 *
 * ## THE 128-BIT COPY IS A VERBATIM 16-BYTE GIF TEMPLATE
 *
 * One qword read from `0x2444b0` and written straight into the packet at `+16`. The
 * contents are never inspected, so whatever GIF tag it holds is data, not code -- and
 * that is why the compiler could use a qword move at all.
 *
 * ## FOUR VERTICES, FOUR COLOURS, FOUR UV WORDS -- 144 BYTES
 *
 *   | offset | value |
 *   |---|---|
 *   | +0..+15 | DMA tag `0x10000008` / 0 / 0 / `0x50000008` |
 *   | +16 | the 16-byte template, via `lq`/`sq` |
 *   | +32 | `vaGetFrameTex(frame)` |
 *   | +40 | 348 |
 *   | +48, +72, +96, +120 | `corners[0..3]` |
 *   | +56 | 0 |
 *   | +64, +88, +112, +136 | the four vertices |
 *   | +80 | `texW << 4` |
 *   | +104 | `texH << 20` |
 *   | +128 | `(texH << 20) + (texW << 4)` |
 *
 * `qwc = 8` covers `+16..+143`, and the cursor advances 16 then 16 then 112.
 * `hudTextureDrawFrameQuad` is the two-vertex, single-alpha version of the same packet
 * with `qwc = 5` and the constant 342 where this one has 348.
 *
 * The four UV words are `0`, `texW<<4`, `texH<<20`, and their **sum** -- `addu`, not
 * `or`, as in the two-vertex variant.
 *
 * ## THE VERTEX CORNERS ARE ORDERED TL, TR, BL, BR AND EACH REBUILDS BOTH ORIGINS
 *
 *     (x, y) (x+w, y) (x, y+h) (x+w, y+h)
 *
 * with `* 16`, `+ origin`, `- 8` per axis per vertex -- and `0x240490`, `0x240494` and
 * `0x24836c` each reloaded with their own `lui`/`lw` pair **four times**. Twelve
 * redundant loads of three globals in one function.
 *
 * ## THE EPILOGUE IS SHREDDED THROUGH THE VERTEX ARITHMETIC
 *
 * `ld $16` at 0x45de34, `ld $23`/`ld $30` at 0x45de70, `ld $20` at 0x45de88,
 * `ld $31` at 0x45dec4, `ld $21` at 0x45ded8, `ld $22` at 0x45df24 -- each callee-saved
 * register restored on the instruction after its final use, more than eighty
 * instructions before the `jr`. A conventional epilogue block is a different function.
 */
void hudTextureDrawFrameQuadColored_Metropolis(int frame, int x, int y, int w, int h,
                                               const unsigned int *corners)
{
    unsigned char *chain = g_hudDmaChainCursor;
    unsigned char *body;
    unsigned char *entry = g_hudTextureEntriesB + g_hudFrameTable[frame * 2 + 1] * 8;
    int texW = 1 << entry[6];
    int texH = 1 << entry[7];

    *(unsigned int *)(chain + 0) = 0x10000008u;
    *(unsigned int *)(chain + 4) = 0u;
    *(unsigned int *)(chain + 8) = 0u;
    *(unsigned int *)(chain + 12) = 0x50000008u;

    /* `lq`/`sq`: a single 128-bit move, and the reason this file is matchable: NO. */
    *(unsigned long long *)(chain + 16) = *(unsigned long long *)(g_hudQuadGifTemplate);
    *(unsigned long long *)(chain + 24) = *(unsigned long long *)(g_hudQuadGifTemplate + 8);
    g_hudDmaChainCursor = chain + 16;

    body = chain + 32;
    g_hudDmaChainCursor = body;

    *(unsigned long long *)(chain + 32) = vaGetFrameTex_Metropolis(frame);
    *(unsigned long long *)(body + 8) = 348ull;
    *(unsigned long long *)(body + 24) = 0ull;

    *(unsigned long long *)(body + 16) = corners[0];
    *(unsigned long long *)(body + 32) =
        ((unsigned long long)g_hudQuadZ << 32)
        | ((unsigned long long)(y * 16 + g_hudOriginY - 8) << 16)
        | (unsigned int)(x * 16 + g_hudOriginX - 8);
    *(unsigned long long *)(body + 48) = (unsigned long long)(texW << 4);

    *(unsigned long long *)(body + 40) = corners[1];
    *(unsigned long long *)(body + 56) =
        ((unsigned long long)g_hudQuadZ << 32)
        | ((unsigned long long)(y * 16 + g_hudOriginY - 8) << 16)
        | (unsigned int)((x + w) * 16 + g_hudOriginX - 8);
    *(unsigned long long *)(body + 72) = (unsigned long long)(texH << 20);

    *(unsigned long long *)(body + 64) = corners[2];
    *(unsigned long long *)(body + 80) =
        ((unsigned long long)g_hudQuadZ << 32)
        | ((unsigned long long)((y + h) * 16 + g_hudOriginY - 8) << 16)
        | (unsigned int)(x * 16 + g_hudOriginX - 8);
    *(unsigned long long *)(body + 96) =
        (unsigned long long)((texH << 20) + (texW << 4));   /* addu, not or */

    *(unsigned long long *)(body + 88) = corners[3];
    *(unsigned long long *)(body + 104) =
        ((unsigned long long)g_hudQuadZ << 32)
        | ((unsigned long long)((y + h) * 16 + g_hudOriginY - 8) << 16)
        | (unsigned int)((x + w) * 16 + g_hudOriginX - 8);

    g_hudDmaChainCursor = g_hudDmaChainCursor + 112;
}
