/* Match-setup fade state machines and frame renderer
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_levelEntryFadeStage_Metropolis;                           /* 0x2496a8 */
extern int g_levelEntryFadeTimer_Metropolis;                           /* 0x2496ac */
extern int g_levelEntryFadeOwner_Metropolis;                           /* 0x2496b0 */
extern int g_levelEntryFadeLatch_Metropolis;                           /* 0x2496b4 */
extern int g_levelEntryFadeRandomDelay_Metropolis;                     /* 0x2496b8 */
extern float g_levelEntryFadeDisplayScalar_Metropolis;                 /* 0x2496bc */
extern int g_levelSceneLoadGate_Metropolis;                            /* 0x24040c */
extern int g_levelMatchSetupFadeTimer_Metropolis;                      /* 0x34f690 */
extern int g_levelMatchSetupFadeStage_Metropolis;                      /* 0x34f694 */
extern float g_levelMatchSetupCameraPosition_Metropolis[4];            /* 0x34f6a0 */
extern float g_levelMatchSetupCameraEuler_Metropolis[12];              /* 0x34f6b0 */
extern int g_levelMatchSetupBackdropTextureIndex_Metropolis;           /* 0x34f68c */
extern float g_renderCameraPosition_Metropolis[4];                     /* 0x249fc0 */
extern float g_renderCameraMatrix_Metropolis[12];                      /* 0x249fe0 */
extern int g_levelMatchSetupHalfWidth_Metropolis;                      /* 0x249698 */
extern int g_levelMatchSetupHalfHeight_Metropolis;                     /* 0x2496a0 */
extern int g_levelMatchSetupWidthInitialized_Metropolis;               /* 0x24969c */
extern int g_levelMatchSetupHeightInitialized_Metropolis;              /* 0x2496a4 */
extern int g_renderScreenWidth_Metropolis;                             /* 0x240480 */
extern int g_renderScreenHeight_Metropolis;                            /* 0x240484 */
extern float g_levelMatchSetupOverlayScale_Metropolis;                 /* 0x246884 */
extern int g_levelMatchSetupTextureScrollV_Metropolis;                 /* 0x246888 */

extern int levelSceneLoadHasAdvanced_Metropolis(void);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void levelSetLoadingFadeScalar_Metropolis(float fade);
extern void matrixFromEuler3x3_Metropolis(float *out, const float *euler);
extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void vaSetupGifPaging_Metropolis(int pageCount);
extern void levelLoadDrawScrollingEffectTexturePair_Metropolis(int textureIndex);
extern void vaDrawScreenOverlay_Metropolis(int red, int green, int blue, int alpha);
extern void *vaGetEffectTex_Metropolis(int textureId);
extern void renderDrawEffectQuad_Metropolis(
    int x, int y, int width, int height, int u, int v, int uWidth, int vHeight,
    unsigned int color, void *texture);
extern void matchSetupDrawGridAndTitle_Metropolis(int titleId);
extern void metropolisRecoveredDirectCall_0053f1f0(void);
extern void metropolisRecoveredDirectCall_0053edc8(int *halfWidth, int *halfHeight);
extern void metropolisRecoveredDirectCall_0053e5f0(void);
extern void matchSetupDrawEffectTextureAvailabilityRow_Metropolis(void);
extern void vaDoGifPaging_Metropolis(void);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern void levelLoadSceneCore_Metropolis(int unused0, int unused1);

/* func_0053D000  27 instructions
 * contract : (owner) -> true; initialize entry-fade state, choose a 26..35-frame random delay, and load the scene core
 * confidence: high -- all six global writes, random bounds, scene arguments, and return value are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
int func_0053D000(int owner)
{
    g_levelEntryFadeOwner_Metropolis = owner;
    g_levelEntryFadeDisplayScalar_Metropolis = 1.0f;
    g_levelEntryFadeTimer_Metropolis = 90;
    g_levelEntryFadeStage_Metropolis = 0;
    g_levelEntryFadeLatch_Metropolis = 0;
    g_levelEntryFadeRandomDelay_Metropolis =
        randomIntRangeInclusive_Metropolis(26, 35);
    levelLoadSceneCore_Metropolis(0, 0);
    return 1;
}

/* levelLoadTickEntryFadeState  93 instructions
 * contract : (allowComplete) -> bool; advances the three-stage entry timer, updates its display scalar, forcibly clears the shared loading fade, and reports permitted completion
 * confidence: high -- every state arm, timer replacement, independent display source, conditional result, and final fade call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : stage two derives its display from the match-setup timer at 0x34f690 rather than its own timer; out-of-range stages are accepted
 */
int levelLoadTickEntryFadeState_Metropolis(int allowComplete)
{
    int complete = 0;

    if (levelSceneLoadHasAdvanced_Metropolis())
        g_levelSceneLoadGate_Metropolis = 0;

    if (g_levelEntryFadeStage_Metropolis == 0) {
        if (vaFastDecTimeInt_Metropolis(&g_levelEntryFadeTimer_Metropolis)) {
            g_levelEntryFadeStage_Metropolis = 1;
            g_levelEntryFadeTimer_Metropolis = 90;
        } else {
            g_levelEntryFadeDisplayScalar_Metropolis =
                (float)g_levelEntryFadeTimer_Metropolis / 90.0f;
        }
    } else if (g_levelEntryFadeStage_Metropolis == 1) {
        if (vaFastDecTimeInt_Metropolis(&g_levelEntryFadeTimer_Metropolis)) {
            g_levelEntryFadeStage_Metropolis = 2;
            g_levelEntryFadeTimer_Metropolis = 30;
        }
        g_levelEntryFadeDisplayScalar_Metropolis = 0.0f;
    } else if (g_levelEntryFadeStage_Metropolis == 2) {
        if (vaFastDecTimeInt_Metropolis(&g_levelEntryFadeTimer_Metropolis))
            complete = allowComplete;
        g_levelEntryFadeDisplayScalar_Metropolis =
            1.0f - (float)g_levelMatchSetupFadeTimer_Metropolis / 30.0f;
    }

    levelSetLoadingFadeScalar_Metropolis(0.0f);
    return complete;
}

/* levelLoadTickMatchSetupFadeState  86 instructions
 * contract : (allowComplete) -> bool; advances the four-stage match-setup fade and reports completion only after the gated final countdown
 * confidence: high -- stage dispatch, all replacement durations, fade formulas, the frozen final timer, and return selection are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : stage one publishes timer/30 after replacing an expired timer with 300, producing 10.0; invalid stages perform no fade write
 */
int levelLoadTickMatchSetupFadeState_Metropolis(int allowComplete)
{
    int complete = 0;

    if (g_levelMatchSetupFadeStage_Metropolis == 0) {
        if (vaFastDecTimeInt_Metropolis(&g_levelMatchSetupFadeTimer_Metropolis)) {
            g_levelMatchSetupFadeStage_Metropolis = 1;
            g_levelMatchSetupFadeTimer_Metropolis = 30;
        }
        levelSetLoadingFadeScalar_Metropolis(1.0f);
    } else if (g_levelMatchSetupFadeStage_Metropolis == 1) {
        if (vaFastDecTimeInt_Metropolis(&g_levelMatchSetupFadeTimer_Metropolis)) {
            g_levelMatchSetupFadeStage_Metropolis = 2;
            g_levelMatchSetupFadeTimer_Metropolis = 300;
        }
        levelSetLoadingFadeScalar_Metropolis(
            (float)g_levelMatchSetupFadeTimer_Metropolis / 30.0f);
    } else if (g_levelMatchSetupFadeStage_Metropolis == 2) {
        if (vaFastDecTimeInt_Metropolis(&g_levelMatchSetupFadeTimer_Metropolis)) {
            g_levelMatchSetupFadeTimer_Metropolis = 30;
            g_levelMatchSetupFadeStage_Metropolis = 3;
        }
        levelSetLoadingFadeScalar_Metropolis(0.0f);
    } else if (g_levelMatchSetupFadeStage_Metropolis == 3) {
        if (allowComplete &&
            vaFastDecTimeInt_Metropolis(&g_levelMatchSetupFadeTimer_Metropolis))
            complete = 1;
        levelSetLoadingFadeScalar_Metropolis(
            1.0f - (float)g_levelMatchSetupFadeTimer_Metropolis / 30.0f);
    }

    return complete;
}

/* levelLoadRenderMatchSetupFrame  124 instructions
 * contract : () -> void; installs the match-setup camera, lazily snapshots screen halves, draws the scrolling backdrop and four clipped texture quadrants, then draws setup UI
 * confidence: high -- qword camera copy, lazy dimensions, ten-lane quad ABIs, texture ids, UV clipping, overlay truncation, and complete draw order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : texture-scroll V is unchecked; 256-V is allowed to become negative and the overlay alpha is unclamped
 */
void levelLoadRenderMatchSetupFrame_Metropolis(void)
{
    void *texture;
    int v;
    unsigned int color = 0x80808080u;
    int i;

    matrixFromEuler3x3_Metropolis(
        g_renderCameraMatrix_Metropolis, g_levelMatchSetupCameraEuler_Metropolis);
    for (i = 0; i < 4; ++i)
        g_renderCameraPosition_Metropolis[i] =
            g_levelMatchSetupCameraPosition_Metropolis[i];
    renderRefreshCameraBasisVectors_Metropolis();

    if (g_levelMatchSetupWidthInitialized_Metropolis == 0) {
        g_levelMatchSetupWidthInitialized_Metropolis = 1;
        g_levelMatchSetupHalfWidth_Metropolis = g_renderScreenWidth_Metropolis >> 1;
    }
    if (g_levelMatchSetupHeightInitialized_Metropolis == 0) {
        g_levelMatchSetupHeightInitialized_Metropolis = 1;
        g_levelMatchSetupHalfHeight_Metropolis = g_renderScreenHeight_Metropolis >> 1;
    }

    vaSetupGifPaging_Metropolis(1);
    levelLoadDrawScrollingEffectTexturePair_Metropolis(
        g_levelMatchSetupBackdropTextureIndex_Metropolis + 26);
    vaDrawScreenOverlay_Metropolis(
        0, 0, 0, (int)(g_levelMatchSetupOverlayScale_Metropolis * 128.0f));

    texture = vaGetEffectTex_Metropolis(0x18);
    v = g_levelMatchSetupTextureScrollV_Metropolis;
    renderDrawEffectQuad_Metropolis(
        0, 0, g_levelMatchSetupHalfWidth_Metropolis,
        g_levelMatchSetupHalfHeight_Metropolis,
        0, v, 256, 256 - v, color, texture);
    texture = vaGetEffectTex_Metropolis(0x19);
    v = g_levelMatchSetupTextureScrollV_Metropolis;
    renderDrawEffectQuad_Metropolis(
        g_levelMatchSetupHalfWidth_Metropolis, 0,
        g_levelMatchSetupHalfWidth_Metropolis,
        g_levelMatchSetupHalfHeight_Metropolis,
        0, v, 256, 256 - v, color, texture);
    texture = vaGetEffectTex_Metropolis(0x16);
    v = g_levelMatchSetupTextureScrollV_Metropolis;
    renderDrawEffectQuad_Metropolis(
        0, g_levelMatchSetupHalfHeight_Metropolis,
        g_levelMatchSetupHalfWidth_Metropolis,
        g_levelMatchSetupHalfHeight_Metropolis,
        0, 0, 256, 256 - v, color, texture);
    texture = vaGetEffectTex_Metropolis(0x17);
    v = g_levelMatchSetupTextureScrollV_Metropolis;
    renderDrawEffectQuad_Metropolis(
        g_levelMatchSetupHalfWidth_Metropolis,
        g_levelMatchSetupHalfHeight_Metropolis,
        g_levelMatchSetupHalfWidth_Metropolis,
        g_levelMatchSetupHalfHeight_Metropolis,
        0, 0, 256, 256 - v, color, texture);

    matchSetupDrawGridAndTitle_Metropolis(10);
    metropolisRecoveredDirectCall_0053f1f0();
    metropolisRecoveredDirectCall_0053edc8(
        &g_levelMatchSetupHalfWidth_Metropolis,
        &g_levelMatchSetupHalfHeight_Metropolis);
    metropolisRecoveredDirectCall_0053e5f0();
    matchSetupDrawEffectTextureAvailabilityRow_Metropolis();
    vaDoGifPaging_Metropolis();
}
