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

/* fontPrintWindowListWrapper_Metropolis  11 instructions
 * contract : sign-extend texture id and shift two stack outputs into callee lanes seven/eight
 * confidence: high -- all register and stack lanes are proven by objdump
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : two incoming integer lanes are intentionally discarded; retail saves ra by qword
 *
 * ## NORMALIZES THE TEXTURE ID AND REPACKS THE LIST PRINTER ABI
 */
void fontPrintWindowListWrapper_Metropolis(
    float scale, void *window, const void *items, int itemCount,
    int selectedIndex, unsigned int textureId, const void *fontData,
    int unusedLane6, int unusedLane7, int *outWidth, int *outHeight)
{
    (void)unusedLane6;
    (void)unusedLane7;
    fontPrintWindowList_Metropolis(
        scale, window, items, itemCount, selectedIndex,
        (short)textureId, fontData, outWidth, outHeight);
}
