/* Holoshield distance-faded and lifetime-faded draw callbacks A/C.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int g_holoshieldDrawBEnableBillboards;       /* 0x247428 */
extern int g_holoshieldDrawBEnableTexture11Team;    /* 0x24742c */
extern int g_holoshieldDrawBEnableTexture11Fixed;   /* 0x247430 */
extern int g_holoshieldDrawBEnableGrowingTexture8;  /* 0x247434 */
extern int g_holoshieldDrawBEnableEffectPairA;      /* 0x247438 */
extern int g_holoshieldDrawBEnableEffectPairB;      /* 0x24743c */
extern int g_holoshieldDrawBEnableEffectPairC;      /* 0x247440 */
extern float g_holoshieldNearFadeStart;              /* 0x247444 */
extern float g_holoshieldNearFadeEnd;                /* 0x247448 */
extern float g_holoshieldFarFadeStart;               /* 0x24744c */
extern float g_holoshieldFarFadeEnd;                 /* 0x247450 */
extern unsigned int g_holoshieldDrawBBillboardColors[]; /* 0x247458 */
extern unsigned int g_holoshieldDrawBTexture11Colors[]; /* 0x247478 */
extern unsigned int g_holoshieldDrawBEffectCColors[];   /* 0x247498 */
extern unsigned int g_holoshieldDrawAFarTexture11Colors[]; /* 0x2474b8 */
extern unsigned int g_holoshieldDrawAFarTexture8Colors[];  /* 0x2474d8 */
extern unsigned int g_holoshieldDrawAEffectAColors[];      /* 0x2474f8 */
extern unsigned int g_holoshieldDrawAEffectBColors[];      /* 0x247518 */
extern float g_cameraWorldPosition_Metropolis[4];          /* 0x249fc0 */

extern float randomFloatRange_Metropolis(float lo, float hi);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern float vecDistance3Squared_Metropolis(
    const float *first, const float *second);
extern void vaDrawBillboardQuad_Metropolis(
    const float *position, int textureIndex, unsigned int color, int enabled,
    float scale, float offset, float angle);
extern void holoshieldSetupEffectTexture_Metropolis(
    Moby *moby, const float *position, int textureIndex,
    unsigned int color, int enabled,
    float scale, float offset, float angle);
extern void holoshieldGetEffectTexture_Metropolis(
    Moby *moby, const float *position,
    int textureA, int textureB, unsigned int color, int mode,
    float scaleX, float scaleY, float scaleZ,
    float angleA, float angleB, float depthOffset);

#define HSA_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define HSA_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define HSA_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static void holoshieldAdvanceDrawPhases(unsigned char *pvars)
{
    float delta;

    delta = randomFloatRange_Metropolis(-0.5f, -1.0f) * 0.017453292f;
    HSA_F32(pvars, 0x44) = angleAddWrapPi_Metropolis(
        HSA_F32(pvars, 0x44), delta);
    delta = randomFloatRange_Metropolis(-1.0f, -2.0f) * 0.017453292f;
    HSA_F32(pvars, 0x34) = angleAddWrapPi_Metropolis(
        HSA_F32(pvars, 0x34), delta);
    delta = randomFloatRange_Metropolis(-1.0f, -1.5f) * 0.017453292f;
    HSA_F32(pvars, 0x48) = angleAddWrapPi_Metropolis(
        HSA_F32(pvars, 0x48), delta);
    delta = randomFloatRange_Metropolis(-1.5f, -2.5f) * 0.017453292f;
    HSA_F32(pvars, 0x38) = angleAddWrapPi_Metropolis(
        HSA_F32(pvars, 0x38), delta);
    delta = randomFloatRange_Metropolis(-0.5f, -1.5f) * 0.017453292f;
    HSA_F32(pvars, 0x4C) = angleAddWrapPi_Metropolis(
        HSA_F32(pvars, 0x4C), delta);
    delta = randomFloatRange_Metropolis(-0.5f, -1.5f) * 0.017453292f;
    HSA_F32(pvars, 0x3C) = angleAddWrapPi_Metropolis(
        HSA_F32(pvars, 0x3C), delta);
}

static float holoshieldDistanceFade(
    float distanceSquared, float start, float end)
{
    float fade = distanceSquared < end
        ? (distanceSquared - start) / (end - start) : 1.0f;

    return fade < 0.0f ? 0.0f : fade;
}

static unsigned int holoshieldScaleAlpha(unsigned int color, float scale)
{
    unsigned int alpha = (unsigned int)((int)((float)(color >> 24) * scale)) & 0xFFu;

    if ((alpha & 0x80u) != 0)
        alpha = 0x7Fu;
    return (color & 0x00FFFFFFu) | (alpha << 24);
}

static unsigned int holoshieldScaleAlphaWithBias(
    unsigned int color, float scale, float bias)
{
    unsigned int alpha =
        (unsigned int)((int)((float)(color >> 24) * scale + bias)) & 0xFFu;

    if ((alpha & 0x80u) != 0)
        alpha = 0x7Fu;
    return (color & 0x00FFFFFFu) | (alpha << 24);
}

static unsigned int holoshieldReplaceAlpha(unsigned int color, int alpha)
{
    return (color & 0x00FFFFFFu) | ((unsigned int)alpha << 24);
}

/* holoshieldDrawCallbackA_Metropolis  411 instructions
 * contract : advance shield phases and emit team layers faded across two
 *            camera-distance bands
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner/team and color tables are trusted; divide spans are not
 *            guarded when a configured fade interval has zero width
 *
 * The first distance ramp controls effect pair B. The second controls the
 * texture-11/texture-8 layers. Effect A uses the retail asymmetric formula
 * alpha*(1-nearFade)*3+1 rather than a conventional alpha lerp.
 */
void holoshieldDrawCallbackA_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    unsigned char *player;
    int team;
    float distanceSquared;
    float nearFade;
    float farFade;
    unsigned int color;

    if (moby == 0 || (unsigned char)moby->state == 0xFEu ||
        (unsigned char)moby->state == 0xFDu)
        return;
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0)
        return;
    player = (unsigned char *)HSA_PTR(pvars, 0x2C);
    team = HSA_I32(player, 0x2548);

    holoshieldAdvanceDrawPhases(pvars);
    distanceSquared = vecDistance3Squared_Metropolis(
        moby->position, g_cameraWorldPosition_Metropolis);
    nearFade = holoshieldDistanceFade(
        distanceSquared, g_holoshieldNearFadeStart,
        g_holoshieldNearFadeEnd);
    farFade = holoshieldDistanceFade(
        distanceSquared, g_holoshieldFarFadeStart,
        g_holoshieldFarFadeEnd);

    if (g_holoshieldDrawBEnableBillboards != 0) {
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, g_holoshieldDrawBBillboardColors[team], 1,
            0.1875f, 0.0f, HSA_F32(pvars, 0x34));
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, g_holoshieldDrawBBillboardColors[team], 1,
            0.1875f, 0.0f, -HSA_F32(pvars, 0x3C));
    }
    if (g_holoshieldDrawBEnableTexture11Team != 0) {
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 11,
            g_holoshieldDrawBTexture11Colors[team], 1,
            0.225f, 0.01f, HSA_F32(pvars, 0x38));
    }
    if (farFade > 0.25f && g_holoshieldDrawBEnableTexture11Fixed != 0) {
        color = g_holoshieldDrawAFarTexture11Colors[team];
        if (farFade != 1.0f)
            color = holoshieldScaleAlpha(color, farFade);
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 11, color, 1,
            1.0f, 0.01f, HSA_F32(pvars, 0x38));
    }
    if (farFade > 0.0f && g_holoshieldDrawBEnableGrowingTexture8 != 0) {
        color = g_holoshieldDrawAFarTexture8Colors[team];
        if (farFade != 1.0f)
            color = holoshieldScaleAlpha(color, farFade);
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 8, color, 1,
            1.1f, 0.01f, HSA_F32(pvars, 0x38));
    }
    if (g_holoshieldDrawBEnableEffectPairA != 0) {
        float scale = (1.0f - nearFade) * 3.0f;

        color = g_holoshieldDrawAEffectAColors[team];
        if (scale + 1.0f != 1.0f)
            color = holoshieldScaleAlphaWithBias(color, scale, 1.0f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x44), HSA_F32(pvars, 0x34), 0.0f);
    }
    if (nearFade > 0.2f && g_holoshieldDrawBEnableEffectPairB != 0) {
        color = g_holoshieldDrawAEffectBColors[team];
        if (nearFade != 1.0f)
            color = holoshieldScaleAlpha(color, nearFade);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x48), HSA_F32(pvars, 0x38), 0.02f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x48), HSA_F32(pvars, 0x38), -0.02f);
    }
    if (g_holoshieldDrawBEnableEffectPairC != 0) {
        color = g_holoshieldDrawBEffectCColors[team];
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x4C), HSA_F32(pvars, 0x3C), 0.04f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x4C), HSA_F32(pvars, 0x3C), -0.04f);
    }
}

/* holoshieldDrawCallbackC_Metropolis  465 instructions
 * contract : emit the same distance-gated layers with alpha and draw distance
 *            reduced by the shield lifetime counter
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner/team and color tables are trusted; lifetime arithmetic is
 *            intentionally not clamped before packing into alpha bytes
 *
 * Retail computes some distance-scaled alphas and then discards them by masking
 * to RGB before installing (0x3f - 2*lifetime) as alpha. This reconstruction
 * preserves the observable result and the final drawDist = 0x15-lifetime store.
 */
void holoshieldDrawCallbackC_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    unsigned char *player;
    int team;
    int lifetime;
    int billboardAlpha;
    int layerAlpha;
    float distanceSquared;
    float nearFade;
    float farFade;
    unsigned int color;

    if (moby == 0 || (unsigned char)moby->state == 0xFEu ||
        (unsigned char)moby->state == 0xFDu)
        return;
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0)
        return;
    player = (unsigned char *)HSA_PTR(pvars, 0x2C);
    team = HSA_I32(player, 0x2548);
    lifetime = HSA_I32(pvars, 0x14);
    billboardAlpha = 0x4F - lifetime * 2;
    layerAlpha = 0x3F - lifetime * 2;

    holoshieldAdvanceDrawPhases(pvars);
    distanceSquared = vecDistance3Squared_Metropolis(
        moby->position, g_cameraWorldPosition_Metropolis);
    nearFade = holoshieldDistanceFade(
        distanceSquared, g_holoshieldNearFadeStart,
        g_holoshieldNearFadeEnd);
    farFade = holoshieldDistanceFade(
        distanceSquared, g_holoshieldFarFadeStart,
        g_holoshieldFarFadeEnd);

    if (g_holoshieldDrawBEnableBillboards != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawBBillboardColors[team], billboardAlpha);
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, color, 1,
            0.1875f, 0.0f, HSA_F32(pvars, 0x34));
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, color, 1,
            0.1875f, 0.0f, -HSA_F32(pvars, 0x3C));
    }
    if (g_holoshieldDrawBEnableTexture11Team != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawBTexture11Colors[team], layerAlpha);
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 11, color, 1,
            0.225f, 0.01f, HSA_F32(pvars, 0x38));
    }
    if (farFade > 0.25f && g_holoshieldDrawBEnableTexture11Fixed != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawAFarTexture11Colors[team], layerAlpha);
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 11, color, 1,
            1.0f, 0.01f, HSA_F32(pvars, 0x38));
    }
    if (farFade > 0.0f && g_holoshieldDrawBEnableGrowingTexture8 != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawAFarTexture8Colors[team], layerAlpha);
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 8, color, 1,
            1.1f, 0.01f, HSA_F32(pvars, 0x38));
    }
    if (g_holoshieldDrawBEnableEffectPairA != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawAEffectAColors[team], layerAlpha);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x44), HSA_F32(pvars, 0x34), 0.0f);
    }
    if (nearFade > 0.2f && g_holoshieldDrawBEnableEffectPairB != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawAEffectBColors[team], layerAlpha);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x48), HSA_F32(pvars, 0x38), 0.02f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x48), HSA_F32(pvars, 0x38), -0.02f);
    }
    if (g_holoshieldDrawBEnableEffectPairC != 0) {
        color = holoshieldReplaceAlpha(
            g_holoshieldDrawBEffectCColors[team], layerAlpha);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x4C), HSA_F32(pvars, 0x3C), 0.04f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, color, 0,
            1.0f, 1.0f, 1.0f,
            HSA_F32(pvars, 0x4C), HSA_F32(pvars, 0x3C), -0.04f);
    }
    moby->drawDist = (unsigned char)(0x15 - (unsigned char)lifetime);
}
