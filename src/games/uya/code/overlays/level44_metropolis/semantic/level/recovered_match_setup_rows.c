/* Recovered direct-call match-setup row renderer (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void fontPrintScaled_Metropolis(float x, float y, float scale, unsigned int colour,
                                       const void *text, int slot);            /* 0x4566b0 */
extern void font1PrintRightAligned_Metropolis(int x, int y, unsigned int colour,
                                              const void *text, int slot);     /* 0x456540 */

extern unsigned char g_matchRows[];      /* 0x35f680 -- flags at [0..10], text blocks above */

extern int   g_matchScreenW;   /* 0x240480 -- int, lwc1 + cvt.s.w */
extern int   g_matchScreenH;   /* 0x240484 -- int, same */
extern float g_matchColX;      /* gp-6372 */
extern float g_matchColXOff;   /* gp-6384 */
extern float g_matchRowTop;    /* gp-6388 */
extern float g_matchRowStep;   /* gp-6376 */
extern float g_matchTextScale; /* gp-6336 */

#define MATCH_COLOUR 0x8066CCFFu
#define ROW_INDEXED  12   /* g_matchRows[12] -- a word index, only block 0 uses it */

/* metropolisRecoveredDirectCall_0053f1f0  1496 bytes / 374 instructions
 * proposed : matchSetupDrawRows  == metropolisRecoveredDirectCall_0053f1f0 0x53f1f0
 * evidence : sole caller `levelLoadRenderMatchSetupFrame` -- the same caller as
 *            `matchSetupDrawPanel` and `matchSetupDrawPulsingPrompt` (batches 3-4), and it shares
 *            their `0x8066ccff` colour. Eleven flag-guarded rows of text.
 * contract : (void) -> void
 * confidence: medium-high
 *            `lui $1` constant materialisation
 * matchable: yes -- scanned clean: no MMI, no trapping arithmetic, all 24 `$at` uses are
 *            `lui $1` constant materialisation
 * risks    : the text pointers are `g_matchRows + <literal>`; what those blocks contain is not
 *            visible here. `g_matchRows[12]` is read as a **word** index by block 0 while
 *            `[0..10]` are read as **bytes** -- both readings are traced, but whether they overlap
 *            deliberately is not established.
 *
 * ## THE FLAGS ARE DISABLE FLAGS
 *
 *     lbu  $2,N($17)
 *     bnez $2,<skip>
 *
 * A row draws when its flag is **zero**. Reading them as enable flags inverts the entire screen.
 *
 * ## ELEVEN BLOCKS, AND THE FIRST FOUR EACH DIFFER
 *
 * | flag | row factor | text offset | right-aligned second call |
 * |---|---|---|---|
 * | `[0]` | 0 | +736 | yes, text at `(g_matchRows[12] << 5) + g_matchRows + 64` -- **indexed** |
 * | `[1]` | 1 | +768 | yes, text at +384 |
 * | `[2]` | 2 | +800 | yes, text at +448; **row Y is doubled** (`add.s $f0,$f0,$f0`) |
 * | `[3]` | 3 | +832 | yes, text at +416 |
 * | `[4]` | 4 | +480 | **no** |
 * | `[5]` .. `[10]` | 5..10 | +512, +544, +576, +608, +640, +672 | no |
 *
 * Blocks 4 through 10 are uniform -- text offset `480 + (n - 4) * 32`, single call. Blocks 0-3 are
 * not: one has an *indexed* text pointer, one doubles its Y, and the four right-aligned offsets
 * (`384`, `448`, `416`, and the computed one) are in no arithmetic order.
 *
 * **This is why the function is 1,496 bytes rather than a loop.** It was also the trap: the tail
 * looks like the head. `0x4c1f38` cost a retracted file for exactly this, so every block here was
 * read rather than extrapolated -- and blocks 0-3 would each have been wrong under extrapolation.
 *
 * ## THE COLOUR IS REBUILT AT EVERY CALL SITE
 *
 *     dli  $4,0x8066 / dsll $4,$4,0x10 / ori $4,$4,0xccff
 *
 * Fifteen materialisations of `0x8066ccff` -- once per call, never held in a register across one.
 * Bit 31 is set, so `lui`/`ori` is unusable (batches 4, 12, 25). Hoisting it into a local emits one
 * sequence instead of fifteen.
 *
 * ## Two screen coordinates computed once, three floats reloaded per block
 *
 * `$18` and `$19` are `g_matchColX * screenW` and `(g_matchColX + g_matchColXOff) * screenW`,
 * truncated at entry and held across every block. But `g_matchRowTop`, `g_matchRowStep` and
 * `g_matchTextScale` are **re-loaded from `$gp` inside every block** rather than kept -- eleven
 * reloads each. The row Y is `(top + step * n) * screenH`, truncated, then converted back to float
 * for the call.
 *
 * `0x240480`/`0x240484` are the int screen dimensions pinned in batch 4, loaded `lwc1` +
 * `cvt.s.w` -- the int-through-FPU idiom, and `g_matchScreenH` is re-read in all eleven blocks.
 */
void matchSetupDrawRows_Metropolis(void)
{
    unsigned char *rows = g_matchRows;
    int colA = (int)(g_matchColX * (float)g_matchScreenW);
    int colB = (int)((g_matchColX + g_matchColXOff) * (float)g_matchScreenW);
    int y;

    if (rows[0] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 0.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 736, -1);
        font1PrintRightAligned_Metropolis(colB, y, MATCH_COLOUR,
                                          rows + (*(int *)(rows + ROW_INDEXED) << 5) + 64, -1);
    }

    if (rows[1] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 1.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 768, -1);
        font1PrintRightAligned_Metropolis(colB, y, MATCH_COLOUR, rows + 384, -1);
    }

    if (rows[2] == 0) {
        /* This block doubles the stepped offset before adding the top. */
        float stepped = g_matchRowStep + g_matchRowStep;

        y = (int)((g_matchRowTop + stepped) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 800, -1);
        font1PrintRightAligned_Metropolis(colB, y, MATCH_COLOUR, rows + 448, -1);
    }

    if (rows[3] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 3.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 832, -1);
        font1PrintRightAligned_Metropolis(colB, y, MATCH_COLOUR, rows + 416, -1);
    }

    if (rows[4] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 4.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 480, -1);
    }

    if (rows[5] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 5.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 512, -1);
    }

    if (rows[6] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 6.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 544, -1);
    }

    if (rows[7] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 7.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 576, -1);
    }

    if (rows[8] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 8.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 608, -1);
    }

    if (rows[9] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 9.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 640, -1);
    }

    if (rows[10] == 0) {
        y = (int)((g_matchRowTop + g_matchRowStep * 10.0f) * (float)g_matchScreenH);
        fontPrintScaled_Metropolis((float)colA, (float)y, g_matchTextScale,
                                   MATCH_COLOUR, rows + 672, -1);
    }
}
