/* shelf-compile-profile: g8_opt_stack */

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

extern float fontComputeFitScale_Metropolis( float minimumScale, const void *text, int maxLength, int targetWidth);
extern int font1PrintCentered_Metropolis( int x, int y, unsigned int color, const void *text, int maxLength);
extern void font1PrintRightAligned_Metropolis( int x, int y, unsigned int color, const void *text, int maxLength);
extern void font1PrintLeftAligned_Metropolis( int x, int y, unsigned int color, const void *text, int maxLength);
extern void font1PrintWindow_Metropolis( void *window, unsigned int color, const void *text, int maxLength);
extern void fontPrintCenteredFitWidth_Metropolis( float minimumScale, int x, int y, unsigned int color, const void *text, int maxLength, int targetWidth);

int font1GetTextWidthUnitScale_Metropolis(const void *text, int maxLength)
{
    int previousFont = g_fontCurrent_Metropolis;
    int width;

    vaFontSet_Metropolis(1);
    width = vaGetTextWidthFunc_Metropolis(1.0f, text, maxLength);
    vaFontSet_Metropolis(previousFont);
    return width;
}
