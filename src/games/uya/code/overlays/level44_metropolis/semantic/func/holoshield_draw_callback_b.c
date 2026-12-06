/* Holoshield layered draw callback B.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int g_holoshieldDrawBEnableBillboards;          /* 0x247428 */
extern int g_holoshieldDrawBEnableTexture11Team;       /* 0x24742c */
extern int g_holoshieldDrawBEnableTexture11Fixed;      /* 0x247430 */
extern int g_holoshieldDrawBEnableGrowingTexture8;     /* 0x247434 */
extern int g_holoshieldDrawBEnableEffectPairA;         /* 0x247438 */
extern int g_holoshieldDrawBEnableEffectPairB;         /* 0x24743c */
extern int g_holoshieldDrawBEnableEffectPairC;         /* 0x247440 */
extern unsigned int g_holoshieldDrawBBillboardColors[];/* 0x247458 */
extern unsigned int g_holoshieldDrawBTexture11Colors[];/* 0x247478 */
extern unsigned int g_holoshieldDrawBEffectAColors[];  /* 0x2474f8 */
extern unsigned int g_holoshieldDrawBEffectCColors[];  /* 0x247498 */

extern float randomFloatRange_Metropolis(float lo, float hi);/* 0x474788 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);/* 0x452f08 */
extern void vaDrawBillboardQuad_Metropolis(
    const float *position, int textureIndex, unsigned int color, int enabled,
    float scale, float offset, float angle);            /* 0x4506e8 */
extern void holoshieldSetupEffectTexture_Metropolis(
    Moby *moby, const float *position, int textureIndex,
    unsigned int color, int enabled,
    float scale, float offset, float angle);             /* 0x404820 */
extern void holoshieldGetEffectTexture_Metropolis(
    Moby *moby, const float *position,
    int textureA, int textureB, unsigned int color, int mode,
    float scaleX, float scaleY, float scaleZ,
    float angleA, float angleB, float depthOffset);       /* 0x4049a8 */

#define HOLOB_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define HOLOB_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))
#define HOLOB_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))

/* holoshieldDrawCallbackB_Metropolis  286 instructions
 * contract : jitter six paired phase angles and emit the enabled team/fixed
 *            billboard, setup-texture, and effect-texture layers
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the decompiler dropped nearly every float argument lane; player/team
 *            pointers and all team-indexed color tables are trusted
 */
void holoshieldDrawCallbackB_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    unsigned char *player;
    int team;
    float delta;

    if (moby == 0 || moby->state == 0xfe || moby->state == 0xfd)
        return;
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0)
        return;

    player = (unsigned char *)HOLOB_PTR(pvars, 0x2c);
    team = HOLOB_I32(player, 0x2548);

    delta = randomFloatRange_Metropolis(-0.5f, -1.0f) * 0.017453292f;
    HOLOB_F32(pvars, 0x44) = angleAddWrapPi_Metropolis(
        HOLOB_F32(pvars, 0x44), delta);
    delta = randomFloatRange_Metropolis(-1.0f, -2.0f) * 0.017453292f;
    HOLOB_F32(pvars, 0x34) = angleAddWrapPi_Metropolis(
        HOLOB_F32(pvars, 0x34), delta);
    delta = randomFloatRange_Metropolis(-1.0f, -1.5f) * 0.017453292f;
    HOLOB_F32(pvars, 0x48) = angleAddWrapPi_Metropolis(
        HOLOB_F32(pvars, 0x48), delta);
    delta = randomFloatRange_Metropolis(-1.5f, -2.5f) * 0.017453292f;
    HOLOB_F32(pvars, 0x38) = angleAddWrapPi_Metropolis(
        HOLOB_F32(pvars, 0x38), delta);
    delta = randomFloatRange_Metropolis(-0.5f, -1.5f) * 0.017453292f;
    HOLOB_F32(pvars, 0x4c) = angleAddWrapPi_Metropolis(
        HOLOB_F32(pvars, 0x4c), delta);
    delta = randomFloatRange_Metropolis(-0.5f, -1.5f) * 0.017453292f;
    HOLOB_F32(pvars, 0x3c) = angleAddWrapPi_Metropolis(
        HOLOB_F32(pvars, 0x3c), delta);

    if (g_holoshieldDrawBEnableBillboards != 0) {
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, g_holoshieldDrawBBillboardColors[team], 1,
            0.2f, 0.0f, HOLOB_F32(pvars, 0x34));
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, g_holoshieldDrawBBillboardColors[team], 1,
            0.2f, 0.0f, -HOLOB_F32(pvars, 0x3c));
    }

    if (g_holoshieldDrawBEnableTexture11Team != 0) {
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 11,
            g_holoshieldDrawBTexture11Colors[team], 1,
            0.225f, 0.01f, HOLOB_F32(pvars, 0x38));
    }
    if (g_holoshieldDrawBEnableTexture11Fixed != 0) {
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 11, 0x1510107fu, 1,
            1.0f, 0.01f, HOLOB_F32(pvars, 0x38));
    }

    if (HOLOB_F32(pvars, 0x40) < 1.1f) {
        HOLOB_F32(pvars, 0x40) += 0.05f;
        if (g_holoshieldDrawBEnableGrowingTexture8 != 0) {
            holoshieldSetupEffectTexture_Metropolis(
                moby, moby->position, 8, 0x25204080u, 1,
                HOLOB_F32(pvars, 0x40), 0.01f,
                HOLOB_F32(pvars, 0x38));
        }
        holoshieldSetupEffectTexture_Metropolis(
            moby, moby->position, 8, 0x0f204080u, 1,
            1.1f, 0.01f, HOLOB_F32(pvars, 0x38));
    }

    if (g_holoshieldDrawBEnableEffectPairA != 0) {
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67,
            g_holoshieldDrawBEffectAColors[team], 0,
            1.0f, 1.0f, 1.0f,
            HOLOB_F32(pvars, 0x44), HOLOB_F32(pvars, 0x34), 0.0f);
    }
    if (g_holoshieldDrawBEnableEffectPairB != 0) {
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, 0x2f204080u, 0,
            1.0f, 1.0f, 1.0f,
            HOLOB_F32(pvars, 0x48), HOLOB_F32(pvars, 0x38), 0.02f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67, 0x2f204080u, 0,
            1.0f, 1.0f, 1.0f,
            HOLOB_F32(pvars, 0x48), HOLOB_F32(pvars, 0x38), -0.02f);
    }
    if (g_holoshieldDrawBEnableEffectPairC != 0) {
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67,
            g_holoshieldDrawBEffectCColors[team], 0,
            1.0f, 1.0f, 1.0f,
            HOLOB_F32(pvars, 0x4c), HOLOB_F32(pvars, 0x3c), 0.04f);
        holoshieldGetEffectTexture_Metropolis(
            moby, moby->position, 67, 67,
            g_holoshieldDrawBEffectCColors[team], 0,
            1.0f, 1.0f, 1.0f,
            HOLOB_F32(pvars, 0x4c), HOLOB_F32(pvars, 0x3c), -0.04f);
    }
}
