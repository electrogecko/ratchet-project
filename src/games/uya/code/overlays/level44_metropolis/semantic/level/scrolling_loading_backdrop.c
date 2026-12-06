/* Full scrolling loading backdrop and ornament renderer
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_renderScreenWidth_Metropolis;                             /* 0x240480 */
extern int g_renderScreenHeight_Metropolis;                            /* 0x240484 */
extern float g_loadingBackdropPosition0_Metropolis;                    /* 0x24681c */
extern float g_loadingBackdropStep_Metropolis;                         /* 0x246820 */
extern float g_loadingBackdropPosition1_Metropolis;                    /* 0x249690 */
extern int g_loadingBackdropPosition1Initialized_Metropolis;           /* 0x249694 */
extern float g_levelEntryFadeDisplayScalar_Metropolis;                 /* 0x2496bc */
extern float g_loadingOrnamentX_Metropolis;                            /* 0x246824 */
extern float g_loadingOrnamentY_Metropolis;                            /* 0x246828 */
extern float g_loadingOrnamentWidth_Metropolis;                        /* 0x24682c */
extern float g_loadingOrnamentHeight_Metropolis;                       /* 0x246830 */
extern float g_loadingSpinnerX_Metropolis;                             /* 0x246834 */
extern float g_loadingSpinnerY_Metropolis;                             /* 0x246838 */
extern float g_loadingSpinnerSize_Metropolis;                          /* 0x24683c */
extern int g_vaGsFrame_Metropolis;                                     /* 0x248048 */

extern unsigned int func_0x001321c8(float value);
extern int func_0x00131c68(unsigned int left, unsigned int right);
extern unsigned int func_0x001316d8(unsigned int left, unsigned int right);
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long long value);
extern void *vaGetEffectTex_Metropolis(int textureId);
extern void vaDrawSprite_Metropolis(
    float x, float y, int u, int v, int uWidth, int vHeight,
    unsigned long long color, void *texture, float width, float height);
extern void vaDrawScreenOverlay_Metropolis(int red, int green, int blue, int alpha);
extern void hudTextureDrawFrameQuadRotated_Metropolis(
    float x, float y, float width, float height, float angle,
    int textureWidth, int textureHeight, void *texture);

static unsigned int levelBackdropNormalizeBits(float value)
{
    unsigned int bits = func_0x001321c8(value);
    if (func_0x00131c68(bits, 0) < 0)
        bits = func_0x001316d8(0, bits);
    return bits;
}

static void levelBackdropDrawTile(int textureId, float x, float y,
                                  float width, float height)
{
    void *texture = vaGetEffectTex_Metropolis(textureId);
    vaDrawSprite_Metropolis(
        x, y, 0, 0, 256, 256, 0x69696969ULL, texture, width, height);
}

/* levelLoadDrawScrollingLoadingBackdrop  300 instructions
 * contract : () -> void; advances/wraps two two-by-two backdrop sheets, emits GS state, draws eight tiles, applies entry fade, and draws fixed/rotating ornaments
 * confidence: high -- helper comparisons, GS registers, all eight mixed-ABI sprite calls, texture ids/colors, fade truncation, layout scalars, signed frame remainder, and hidden rotation lane are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scroll/layout globals are unchecked; fade alpha and signed modulo-derived angle are unclamped
 */
void levelLoadDrawScrollingLoadingBackdrop_Metropolis(void)
{
    float width = (float)g_renderScreenWidth_Metropolis;
    float height = (float)g_renderScreenHeight_Metropolis;
    float span = width * 2.0f;
    unsigned int bits;
    void *texture;
    float x;
    float y;
    float size;
    float angle;

    if (!g_loadingBackdropPosition1Initialized_Metropolis) {
        g_loadingBackdropPosition1Initialized_Metropolis = 1;
        g_loadingBackdropPosition1_Metropolis = span;
    }
    g_loadingBackdropPosition0_Metropolis += g_loadingBackdropStep_Metropolis;
    g_loadingBackdropPosition1_Metropolis += g_loadingBackdropStep_Metropolis;
    bits = levelBackdropNormalizeBits(g_loadingBackdropPosition0_Metropolis);
    if (func_0x00131c68(bits, func_0x001321c8(span)) > 0)
        g_loadingBackdropPosition0_Metropolis =
            g_loadingBackdropPosition1_Metropolis + span;
    bits = levelBackdropNormalizeBits(g_loadingBackdropPosition1_Metropolis);
    if (func_0x00131c68(bits, func_0x001321c8(span)) > 0)
        g_loadingBackdropPosition1_Metropolis =
            g_loadingBackdropPosition0_Metropolis + span;

    vaVU0_addGSRegister_Metropolis(8, 5);
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
    vaVU0_addGSRegister_Metropolis(0x47, 0x3004BULL);

    levelBackdropDrawTile(0x2D, g_loadingBackdropPosition0_Metropolis, 0.0f,
                          width, height);
    levelBackdropDrawTile(0x2C, g_loadingBackdropPosition0_Metropolis + width,
                          0.0f, width, height);
    levelBackdropDrawTile(0x2F, g_loadingBackdropPosition0_Metropolis, height,
                          width, height);
    levelBackdropDrawTile(0x2E, g_loadingBackdropPosition0_Metropolis + width,
                          height, width, height);
    levelBackdropDrawTile(0x2D, g_loadingBackdropPosition1_Metropolis, 0.0f,
                          width, height);
    levelBackdropDrawTile(0x2C, g_loadingBackdropPosition1_Metropolis + width,
                          0.0f, width, height);
    levelBackdropDrawTile(0x2F, g_loadingBackdropPosition1_Metropolis, height,
                          width, height);
    levelBackdropDrawTile(0x2E, g_loadingBackdropPosition1_Metropolis + width,
                          height, width, height);

    vaDrawScreenOverlay_Metropolis(
        0, 0, 0,
        (int)((g_levelEntryFadeDisplayScalar_Metropolis * 0.5f + 0.5f) *
              128.0f));

    texture = vaGetEffectTex_Metropolis(0x30);
    vaDrawSprite_Metropolis(
        g_loadingOrnamentX_Metropolis * width,
        g_loadingOrnamentY_Metropolis * height,
        0, 0, 256, 256, 0x8066CCFFULL, texture,
        g_loadingOrnamentWidth_Metropolis * width,
        g_loadingOrnamentHeight_Metropolis * height);

    x = g_loadingSpinnerX_Metropolis * width * 16.0f;
    y = g_loadingSpinnerY_Metropolis * height * 16.0f;
    size = g_loadingSpinnerSize_Metropolis * width * 16.0f;
    angle = (float)(g_vaGsFrame_Metropolis % 120) *
        -6.2831854820251465f / 120.0f;
    texture = vaGetEffectTex_Metropolis(0x31);
    hudTextureDrawFrameQuadRotated_Metropolis(
        x, y, size, size, angle, 0x80, 0x80, texture);
}
