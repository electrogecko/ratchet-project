#include "uya_overlay_types.h"

/* Shared font-window forwarding wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaFontPrintWindowFunc_Metropolis(
    float scaleX, float scaleY,
    void *window, unsigned int color, const void *text, int maxLength,
    unsigned int flags, const void *fontContext);
extern void fontPrintWindowList_Metropolis(
    float scale, void *window, const void *items, int itemCount,
    int selectedIndex, int textureId, const void *fontData,
    int *outWidth, int *outHeight);

/* fontPrintWindowScaled_Metropolis  8 instructions
 * contract : duplicate scale and replace the effect-texture lane with sentinel flags
 * confidence: high -- the seven integer lanes and two float lanes are proven at callers
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : effectTexture is deliberately ignored; all pointers are forwarded unchecked
 *
 * ## EXPANDS ONE SCALE AND SHIFTS THE SEVENTH INTEGER LANE INTO FLAGS
 */
void fontPrintWindowScaled_Metropolis(
    float scale, void *window, unsigned int color, const void *text,
    int maxLength, const void *effectTexture, const void *fontContext,
    unsigned int sentinelFlags)
{
    (void)effectTexture;
    vaFontPrintWindowFunc_Metropolis(
        scale, scale, window, color, text, maxLength,
        sentinelFlags, fontContext);
}
