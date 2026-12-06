/* Scrolling paired effect-texture renderer
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_renderScreenWidth_Metropolis;                             /* 0x240480 */
extern int g_renderScreenHeight_Metropolis;                            /* 0x240484 */
extern float g_loadingEffectScrollPosition0_Metropolis;                /* 0x246814 */
extern float g_loadingEffectScrollStep_Metropolis;                     /* 0x246818 */
extern float g_loadingEffectScrollSpan_Metropolis;                     /* 0x249668 */
extern int g_loadingEffectScrollSpanInitialized_Metropolis;            /* 0x24966c */
extern float g_loadingEffectHalfWidth_Metropolis;                      /* 0x249670 */
extern int g_loadingEffectHalfWidthInitialized_Metropolis;             /* 0x249674 */
extern float g_loadingEffectHeight_Metropolis;                         /* 0x249678 */
extern int g_loadingEffectHeightInitialized_Metropolis;                /* 0x24967c */
extern float g_loadingEffectScrollPosition1_Metropolis;                /* 0x249680 */
extern int g_loadingEffectScrollPosition1Initialized_Metropolis;       /* 0x249684 */
extern float g_loadingEffectHalfHeight_Metropolis;                     /* 0x249688 */
extern int g_loadingEffectHalfHeightInitialized_Metropolis;            /* 0x24968c */

extern unsigned int func_0x001321c8(float value);
extern int func_0x00131c68(unsigned int left, unsigned int right);
extern unsigned int func_0x001316d8(unsigned int left, unsigned int right);
extern void *vaGetEffectTex_Metropolis(int textureId);
extern void vaDrawSprite_Metropolis(
    float x, float y, int u, int v, int uWidth, int vHeight,
    unsigned long long color, void *texture, float width, float height);

static unsigned int levelNormalizeScrollBits(float value)
{
    unsigned int bits = func_0x001321c8(value);
    if (func_0x00131c68(bits, 0) < 0)
        bits = func_0x001316d8(0, bits);
    return bits;
}

/* levelLoadDrawScrollingEffectTexturePair  149 instructions
 * contract : (textureId) -> void; lazily seeds five dimensions, advances/wraps two horizontal positions, and draws the same effect texture twice across the screen
 * confidence: high -- negative-id gate, all lazy globals, helper-based comparisons, reset formulas, repeated texture lookup, mixed float/integer sprite ABI, and color are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scroll step/span are unchecked; three lazily initialized dimensions are not read again by this function but their writes are externally visible
 */
void levelLoadDrawScrollingEffectTexturePair_Metropolis(int textureId)
{
    unsigned int bits;
    void *texture;

    if (textureId < 0) return;
    if (!g_loadingEffectScrollSpanInitialized_Metropolis) {
        g_loadingEffectScrollSpanInitialized_Metropolis = 1;
        g_loadingEffectScrollSpan_Metropolis =
            (float)g_renderScreenWidth_Metropolis * 2.0f;
    }
    if (!g_loadingEffectHalfWidthInitialized_Metropolis) {
        g_loadingEffectHalfWidth_Metropolis =
            (float)g_renderScreenWidth_Metropolis;
        g_loadingEffectHalfWidthInitialized_Metropolis = 1;
    }
    if (!g_loadingEffectHeightInitialized_Metropolis) {
        g_loadingEffectHeight_Metropolis =
            (float)g_renderScreenHeight_Metropolis;
        g_loadingEffectHeightInitialized_Metropolis = 1;
    }
    if (!g_loadingEffectScrollPosition1Initialized_Metropolis) {
        g_loadingEffectScrollPosition1Initialized_Metropolis = 1;
        g_loadingEffectScrollPosition1_Metropolis =
            g_loadingEffectScrollSpan_Metropolis;
    }
    if (!g_loadingEffectHalfHeightInitialized_Metropolis) {
        g_loadingEffectHalfHeightInitialized_Metropolis = 1;
        g_loadingEffectHalfHeight_Metropolis =
            (float)g_renderScreenHeight_Metropolis * 0.5f;
    }

    g_loadingEffectScrollPosition0_Metropolis +=
        g_loadingEffectScrollStep_Metropolis;
    g_loadingEffectScrollPosition1_Metropolis +=
        g_loadingEffectScrollStep_Metropolis;
    bits = levelNormalizeScrollBits(g_loadingEffectScrollPosition0_Metropolis);
    if (func_0x00131c68(
            bits, func_0x001321c8(g_loadingEffectScrollSpan_Metropolis)) > 0)
        g_loadingEffectScrollPosition0_Metropolis =
            g_loadingEffectScrollPosition1_Metropolis +
            g_loadingEffectScrollSpan_Metropolis;
    bits = levelNormalizeScrollBits(g_loadingEffectScrollPosition1_Metropolis);
    if (func_0x00131c68(
            bits, func_0x001321c8(g_loadingEffectScrollSpan_Metropolis)) > 0)
        g_loadingEffectScrollPosition1_Metropolis =
            g_loadingEffectScrollPosition0_Metropolis +
            g_loadingEffectScrollSpan_Metropolis;

    texture = vaGetEffectTex_Metropolis(textureId);
    vaDrawSprite_Metropolis(
        g_loadingEffectScrollPosition0_Metropolis, 0.0f,
        0, 0, 256, 256, 0x69696969ULL, texture,
        g_loadingEffectScrollSpan_Metropolis,
        (float)g_renderScreenHeight_Metropolis);
    texture = vaGetEffectTex_Metropolis(textureId);
    vaDrawSprite_Metropolis(
        g_loadingEffectScrollPosition1_Metropolis, 0.0f,
        0, 0, 256, 256, 0x69696969ULL, texture,
        g_loadingEffectScrollSpan_Metropolis,
        (float)g_renderScreenHeight_Metropolis);
}
