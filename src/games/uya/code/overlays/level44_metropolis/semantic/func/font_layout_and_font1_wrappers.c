/* Font fitting, alignment, and font-one wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_fontCurrent_Metropolis; /* 0x2415f0 */

extern void vaFontSet_Metropolis(int font);
extern int vaGetTextWidthFunc_Metropolis(
    float scale, const void *text, int maxLength);
extern void vaFontPrintFunc_Metropolis(
    float x, float y, float scaleX, float scaleY,
    float offsetX, float offsetY,
    unsigned int color, const void *text, int maxLength,
    int justification, int enabled, unsigned int flags);
extern void vaFontPrintWindowFunc_Metropolis(
    float scaleX, float scaleY, void *window, unsigned int color,
    const void *text, int maxLength, unsigned int flags);

/* fontComputeFitScale_Metropolis  36 instructions
 * contract : measure nonnull text at unit scale and return one unless it exceeds
 *            target width, then return max(target/width, minimum scale)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text and maximum length are trusted; NaN minimum scale follows COP1
 *            comparison behavior and does not replace the computed scale
 *
 * ## NULL TEXT HAS WIDTH ZERO; THE MINIMUM APPLIES ONLY AFTER SHRINKING
 */
float fontComputeFitScale_Metropolis(
    float minimumScale, const void *text, int maxLength, int targetWidth)
{
    int width = text != 0
        ? vaGetTextWidthFunc_Metropolis(1.0f, text, maxLength)
        : 0;
    float scale = 1.0f;

    if (targetWidth < width) {
        scale = (float)targetWidth / (float)width;
        if (scale < minimumScale)
            scale = minimumScale;
    }
    return scale;
}

/* font1GetTextWidthUnitScale_Metropolis  25 instructions
 * contract : install font one, measure at unit scale, restore the exact prior font,
 *            and return the integer width
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : font and text helpers are trusted
 *
 * ## RESTORES THE SAVED GLOBAL VALUE, NOT A FIXED DEFAULT FONT
 */
int font1GetTextWidthUnitScale_Metropolis(const void *text, int maxLength)
{
    int previousFont = g_fontCurrent_Metropolis;
    int width;

    vaFontSet_Metropolis(1);
    width = vaGetTextWidthFunc_Metropolis(1.0f, text, maxLength);
    vaFontSet_Metropolis(previousFont);
    return width;
}

/* font1PrintCentered_Metropolis  56 instructions
 * contract : print with font one, unit scales, zero offsets, centered justification,
 *            then return x minus half the separately measured width
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text/maxLength are trusted; signed width halving rounds toward -infinity
 *
 * ## PRINTS BEFORE MEASURING AND RESTORES FONT ONLY AFTER BOTH OPERATIONS
 */
int font1PrintCentered_Metropolis(
    int x, int y, unsigned int color, const void *text, int maxLength)
{
    int previousFont = g_fontCurrent_Metropolis;
    int width;

    vaFontSet_Metropolis(1);
    vaFontPrintFunc_Metropolis(
        (float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f,
        color, text, maxLength, 1, 0, 0x80000000u);
    width = vaGetTextWidthFunc_Metropolis(1.0f, text, maxLength);
    vaFontSet_Metropolis(previousFont);
    return x - (width >> 1);
}

/* font1PrintRightAligned_Metropolis  46 instructions
 * contract : temporarily install font one and print at integer coordinates with
 *            unit scales, zero offsets, and justification two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text/maxLength and font printer are trusted
 *
 * ## DIFFERS FROM THE LEFT WRAPPER ONLY IN JUSTIFICATION TWO
 */
void font1PrintRightAligned_Metropolis(
    int x, int y, unsigned int color, const void *text, int maxLength)
{
    int previousFont = g_fontCurrent_Metropolis;

    vaFontSet_Metropolis(1);
    vaFontPrintFunc_Metropolis(
        (float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f,
        color, text, maxLength, 2, 0, 0x80000000u);
    vaFontSet_Metropolis(previousFont);
}

/* font1PrintLeftAligned_Metropolis  46 instructions
 * contract : temporarily install font one and print at integer coordinates with
 *            unit scales, zero offsets, and justification zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : text/maxLength and font printer are trusted
 *
 * ## BYTE-FOR-BYTE TWIN OF THE RIGHT WRAPPER EXCEPT ITS JUSTIFICATION LANE
 */
void font1PrintLeftAligned_Metropolis(
    int x, int y, unsigned int color, const void *text, int maxLength)
{
    int previousFont = g_fontCurrent_Metropolis;

    vaFontSet_Metropolis(1);
    vaFontPrintFunc_Metropolis(
        (float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f,
        color, text, maxLength, 0, 0, 0x80000000u);
    vaFontSet_Metropolis(previousFont);
}

/* font1PrintWindow_Metropolis  34 instructions
 * contract : temporarily install font one and print a window at unit x/y scales
 *            with sentinel flags 0x80000000
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : window/text and window printer are trusted; the lower-level optional
 *            context lane is not part of this wrapper's ABI
 *
 * ## ONLY FOUR INTEGER INPUTS; FLAGS ARE CREATED IN T0 AFTER FONT SELECTION
 */
void font1PrintWindow_Metropolis(
    void *window, unsigned int color, const void *text, int maxLength)
{
    int previousFont = g_fontCurrent_Metropolis;

    vaFontSet_Metropolis(1);
    vaFontPrintWindowFunc_Metropolis(
        1.0f, 1.0f, window, color, text, maxLength, 0x80000000u);
    vaFontSet_Metropolis(previousFont);
}

/* fontPrintCenteredFitWidth_Metropolis  42 instructions
 * contract : derive a width-constrained scale, duplicate it across x/y, and print
 *            centered at integer coordinates with zero offsets
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all text metrics and printing arguments are trusted
 *
 * ## TARGET WIDTH IS THE SEVENTH MIXED-ABI ARGUMENT IN T1
 */
void fontPrintCenteredFitWidth_Metropolis(
    float minimumScale, int x, int y, unsigned int color,
    const void *text, int maxLength, int targetWidth)
{
    float scale = fontComputeFitScale_Metropolis(
        minimumScale, text, maxLength, targetWidth);

    vaFontPrintFunc_Metropolis(
        (float)x, (float)y, scale, scale, 0.0f, 0.0f,
        color, text, maxLength, 1, 0, 0x80000000u);
}
