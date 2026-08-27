/* Recovered direct-call match-setup panel draw (Task 16, unnamed recovered-call tier -- not
 * linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern int   engineResolveTextHandle_Metropolis(const void *record);   /* 0x120884, outside the overlay */
extern int   fontDrawTextWindow_Metropolis(int x, int y, int w, int h,
                                           unsigned int colour, const void *record,
                                           int handle);   /* 0x456210, reconstructed batch 27 */

extern int   g_matchPanelScaleX;   /* 0x240480 -- int, loaded lwc1 + cvt.s.w */
extern int   g_matchPanelScaleY;   /* 0x240484 -- int, same */
extern float g_matchPanelLeft;     /* 0x246804, gp-6460 */
extern float g_matchPanelTop;      /* 0x246808, gp-6456 */
extern float g_matchPanelWidth;    /* 0x24680c, gp-6452 -- an EXTENT, see batch 27 */
extern float g_matchPanelHeight;   /* 0x246810, gp-6448 -- an EXTENT, see batch 27 */

extern const unsigned char g_matchPanelRecord[];  /* 0x34fc20 */

#define MATCH_PANEL_COLOUR 0x8066CCFFu

/* metropolisRecoveredDirectCall_0053e5f0  204 bytes / 51 instructions
 * proposed : matchSetupDrawPanel  == metropolisRecoveredDirectCall_0053e5f0 0x53e5f0
 * evidence : it scales four gp-relative floats into a rectangle, resolves a record at `0x34fc20`
 *            to a handle, and hands both plus a colour to `0x456210`. Sole caller is
 *            `levelLoadRenderMatchSetupFrame`, the same caller as `matchSetupDrawPulsingPrompt`
 *            (batch 3), which draws the text over this panel.
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x456210` is itself an unnamed tier entry, so the argument *meaning* past the
 *            rectangle is unconfirmed -- only the register assignment is certain
 *
 * ## A CONSTANT WITH BIT 31 SET IS BUILT WITH `dli`/`dsll`/`ori`, NOT `lui`/`ori`
 *
 *     dli  $8,0x8066
 *     dsll $8,$8,0x10
 *     ori  $8,$8,0xccff        ; -> 0x8066ccff
 *
 * Three instructions where `lui`+`ori` would be two. The reason is sign extension: on the R5900
 * `lui $8,0x8066` sets the full 64-bit register to `0xFFFFFFFF8066_0000`, so the assembled
 * constant would be wrong in the upper word. Shifting a positive halfword left avoids it.
 *
 * **This is a general rule for the overlay, not a local quirk.** Any 32-bit literal with bit 31
 * set is built this way, and a reconstruction that writes the constant plainly will emit
 * `lui`/`ori` and fail to match. Contrast batch 3's `0x66ccff`, which has bit 31 clear and *is*
 * built with `lui`+`ori`.
 *
 * The colour shares its RGB (`0x66ccff`) with the pulsing prompt drawn by the same caller; only
 * the alpha differs -- fixed `0x80` here against the prompt's oscillating byte.
 *
 * ## THE INT-THROUGH-FPU IDIOM AGAIN, ON A SIBLING PAIR
 *
 *     lwc1    $f4,1152($1)     ; 0x240480
 *     cvt.s.w $f4,$f4
 *     lwc1    $f5,1156($1)     ; 0x240484
 *     cvt.s.w $f5,$f5
 *
 * Both are **ints** loaded straight into FP registers and converted, exactly as batch 3 found for
 * `0x240484` alone. Seeing `0x240480` and `0x240484` used as an x/y pair confirms they are a
 * screen-dimension couple, and that neither is a float. Declaring either `float` corrupts any
 * reconstruction silently -- the bits are a small integer, so the wrong reading produces a
 * denormal rather than an obvious error.
 *
 * ## Four coordinates, two scales, and the pairing is not the obvious one
 *
 *     left   *= scaleX     right  *= scaleX
 *     bottom *= scaleY     top    *= scaleY
 *
 * but they are *emitted* interleaved (`$f2*$f4`, `$f0*$f4`, `$f1*$f5`, `$f3*$f5`) and truncated
 * into `$18`, `$20`, `$17`, `$19` in an order that does not match the argument order they are
 * later moved into (`$4=$18, $5=$17, $6=$20, $7=$19`). Read the final `daddu`s, not the `trunc`
 * order, to get the rectangle right.
 *
 * ## CORRECTED IN BATCH 27: THE LAST TWO RECTANGLE VALUES ARE EXTENTS
 *
 * `0x456210` is now reconstructed as `fontDrawTextWindow`, and it **adds** its third and fourth
 * integers to its first and second before using them as the window's far edges. So they are a
 * width and a height, not a right and a bottom, and `g_matchPanelRight`/`g_matchPanelBottom` are
 * scaled **sizes**. The emitted arithmetic here is unchanged; only the names were wrong.
 *
 * The first call (`0x120884`) is outside the overlay's TSV entirely -- a base-game routine -- so
 * its contract cannot be recovered from this image.
 */
void matchSetupDrawPanel_Metropolis(void)
{
    float scaleX = (float)g_matchPanelScaleX;
    float scaleY = (float)g_matchPanelScaleY;
    int x      = (int)(g_matchPanelLeft   * scaleX);
    int width  = (int)(g_matchPanelWidth  * scaleX);
    int y      = (int)(g_matchPanelTop    * scaleY);
    int height = (int)(g_matchPanelHeight * scaleY);
    int handle = engineResolveTextHandle_Metropolis(g_matchPanelRecord);

    fontDrawTextWindow_Metropolis(x, y, width, height,
                                  MATCH_PANEL_COLOUR, g_matchPanelRecord, handle);
}
