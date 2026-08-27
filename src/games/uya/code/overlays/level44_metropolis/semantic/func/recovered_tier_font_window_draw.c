/* Recovered direct-call windowed text draw (Task 16, unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void vaFontSet_Metropolis(int font);                                    /* 0x4534e8 */
extern void fontInitTextWindow_Metropolis(void *window, int y0, int y1, int x0,
                                          int x1, int x, int y, int flags);    /* 0x454d78 */
extern void vaFontPrintWindowFunc_Metropolis(void *window, unsigned int colour,
                                             const void *record, int handle,
                                             unsigned int mode, float sx, float sy); /* 0x454db0 */

extern int g_currentFont;   /* 0x2415f0, gp-27472 */

#define WINDOW_RESULT_OFF 30   /* halfword read back out of the stack window */

/* metropolisRecoveredDirectCall_00456210  216 bytes / 54 instructions
 * proposed : fontDrawTextWindow  == metropolisRecoveredDirectCall_00456210 0x456210
 * evidence : it saves the current font, switches to font 1, builds a text window from its first
 *            four integers, prints through `vaFontPrintWindowFunc`, restores the font, and returns
 *            a halfword from the window. Sole caller is `matchSetupDrawPanel` (batch 4).
 * contract : (int x, int y, int w, int h, unsigned int colour, const void *record, int handle)
 *            -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the returned halfword at window `+0x1e` is produced by `vaFontPrintWindowFunc`
 *            (2,512 bytes, unread); calling it a line count or height is inference
 *
 * ## IT CORRECTS BATCH 4: THE THIRD AND FOURTH ARGUMENTS ARE EXTENTS, NOT COORDINATES
 *
 *     $5 = y;   $7 = x;
 *     $6 = $5 + $18;      /- y + arg4 -/
 *     $8 = $7 + $19;      /- x + arg3 -/
 *
 * The third and fourth arguments are **added** to the first two before being handed to
 * `fontInitTextWindow` as the far edges. So they are a **width and a height**, not a right and a
 * bottom.
 *
 * `matchSetupDrawPanel` (`level/recovered_match_setup_panel.c`, batch 4) names them `right` and
 * `bottom` and computes them as `g_matchPanelRight * scaleX` and `g_matchPanelBottom * scaleY`.
 * Those globals are therefore **extents scaled into a size**, and the batch-4 file's parameter
 * names are wrong even though its call is right. Correct that file when it is next touched; I have
 * not edited it here because the arithmetic it emits is unaffected.
 *
 * This is exactly the retro-fit that batch 4's own note predicted -- "reconstructing `0x456210`
 * will retro-fit meaning onto this function's last three arguments, so revisit this file
 * afterwards." The tier's internal call graph pays back when it is walked callee-first.
 *
 * ## THE FONT IS SAVED AND RESTORED AROUND THE DRAW
 *
 *     lw  $23,-27472($28)      ; in the jal delay slot: capture the OLD font first
 *     jal vaFontSet(1)
 *     ...
 *     jal vaFontSet($23)       ; restore
 *
 * The capture rides the delay slot of the very call that overwrites it, so the load happens before
 * `vaFontSet` runs. Reading the global after the call would return 1. Font `1` is a literal.
 *
 * ## The window lives on the stack and is both output and input
 *
 * `$29 + 16` is passed to `fontInitTextWindow` and then to `vaFontPrintWindowFunc`, and afterwards
 * `lh $2,30($29)` reads a halfword from `$29 + 30` -- i.e. window `+0x0e`. So the print routine
 * writes back into the window and this function returns that field. `stack[0] = 0` is stored
 * separately in a delay slot and is not part of the window.
 *
 * ## `0x80000000` again, built the long way
 *
 *     dli  $8,0x8000
 *     dsll $8,$8,0x10
 *
 * Bit 31 set, so `lui` is unusable -- the sign-extension rule from batches 4, 12 and 25. Note this
 * one stops at `dsll 16` with no `ori`, because the low half is zero.
 *
 * Both scale arguments are `1.0f`, built once into `$f12` and copied to `$f13` with `mov.s`.
 */
int fontDrawTextWindow_Metropolis(int x, int y, int w, int h, unsigned int colour,
                                  const void *record, int handle)
{
    unsigned char window[112];
    int savedFont = g_currentFont;

    vaFontSet_Metropolis(1);

    fontInitTextWindow_Metropolis(window, y, y + h, x, x + w, x, y, 16);
    vaFontPrintWindowFunc_Metropolis(window, colour, record, handle,
                                     0x80000000u, 1.0f, 1.0f);

    vaFontSet_Metropolis(savedFont);

    return *(short *)(window + WINDOW_RESULT_OFF - 16);
}
