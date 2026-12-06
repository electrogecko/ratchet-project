/* Shared scaled-font print wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaFontPrintFunc_Metropolis(
    float x, float y, float scaleX, float scaleY,
    float offsetX, float offsetY,
    int color, const void *text, int maxLength,
    int justification, int flags, unsigned int sentinel);

static void fontPrintCenteredScaledCommon(
    int x, int y, float scale, int color, const void *text, int maxLength)
{
    vaFontPrintFunc_Metropolis(
        (float)x, (float)y, scale, scale, 0.0f, 0.0f,
        color, text, maxLength, 1, 0, 0x80000000u);
}

/* fontPrintCenteredScaled_Metropolis  23 instructions
 * contract : print at integer x/y with equal scale and centered justification
 * confidence: high -- independent float/integer ABI lanes are proven by objdump
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text and maximum length are forwarded unchecked
 *
 * ## EXPANDS ONE SCALE TO BOTH AXES AND SELECTS JUSTIFICATION ONE
 */
void fontPrintCenteredScaled_Metropolis(
    int x, int y, float scale, int color, const void *text, int maxLength)
{
    fontPrintCenteredScaledCommon(x, y, scale, color, text, maxLength);
}

/* fontPrintCenteredScaledAlt_Metropolis  23 instructions
 * contract : byte-identical duplicate of fontPrintCenteredScaled
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text and maximum length are forwarded unchecked
 *
 * ## DUPLICATES THE SAME CENTERED SCALED PRINT CALL
 */
void fontPrintCenteredScaledAlt_Metropolis(
    int x, int y, float scale, int color, const void *text, int maxLength)
{
    fontPrintCenteredScaledCommon(x, y, scale, color, text, maxLength);
}

/* fontPrintScaled_Metropolis  13 instructions
 * contract : print at float x/y with equal scale and justification zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text and maximum length are forwarded unchecked
 *
 * ## FORWARDS FLOAT COORDINATES WITH ZERO OFFSETS AND DEFAULT JUSTIFICATION
 */
void fontPrintScaled_Metropolis(
    float x, float y, float scale, int color, const void *text, int maxLength)
{
    vaFontPrintFunc_Metropolis(
        x, y, scale, scale, 0.0f, 0.0f,
        color, text, maxLength, 0, 0, 0x80000000u);
}
