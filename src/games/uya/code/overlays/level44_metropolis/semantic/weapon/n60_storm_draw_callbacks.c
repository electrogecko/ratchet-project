/* N60 Storm weapon and projectile draw callbacks.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct N60DrawVec4 {
    float x;
    float y;
    float z;
    float w;
} N60DrawVec4;

extern int *g_missionCount;                                     /* 0x2412a0 */
extern float g_n60StormShotFlashThreshold;                       /* 0x246e24 */
extern int vaFastDecTimeShort_Metropolis(short *timer);          /* 0x451ba8 */
extern float randomAngleRadians_Metropolis(void);                /* 0x474728 */
extern float randomFloatRange_Metropolis(float lo, float hi);    /* 0x474788 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);/* 0x451d78 */
extern float vecLength_Metropolis(const float *vector);          /* 0x451ff0 */
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);/* 0x4835a8 */
extern void vaDrawBillboardQuad_Metropolis(
    const float *position, int textureIndex, unsigned int color, int enabled,
    float scale, float offset, float angle);                     /* 0x4506e8 */
extern void n60StormDrawEmitSparkParticle_Metropolis(Moby *moby);/* 0x3c3388 */
extern void n60StormShotDrawCameraFacingFlash_Metropolis(Moby *moby);/* 0x3d8bf0 */

/* n60StormDrawCallback_Metropolis  153 instructions
 * contract : gate the weapon's delayed effect, emit two sparks, then draw four
 *            layered billboards at the selected pVar position
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the decompiler dropped or shifted the three float argument lanes
 *            on every billboard call
 */
void n60StormDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    const float *position;

    if (moby == 0 || moby->oClass != 0x1094 ||
        moby->state == 0xfe || moby->state == 0xfd) {
        return;
    }

    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0 ||
        vaFastDecTimeShort_Metropolis((short *)(pvars + 0x50)) != 0) {
        return;
    }

    n60StormDrawEmitSparkParticle_Metropolis(moby);
    n60StormDrawEmitSparkParticle_Metropolis(moby);
    position = *(short *)(pvars + 0x64) != 0
        ? (const float *)(pvars + 0x00)
        : (const float *)(pvars + 0x10);

    vaDrawBillboardQuad_Metropolis(
        position, 49, 0x3f204090u, 1,
        0.6f, 0.0f, randomAngleRadians_Metropolis());
    vaDrawBillboardQuad_Metropolis(
        position, 49, 0x3f204090u, 1,
        0.6f, 0.0f, randomAngleRadians_Metropolis());
    vaDrawBillboardQuad_Metropolis(
        position, 11, 0x3f204090u, 1,
        0.6f, 0.08f, 0.0f);
    vaDrawBillboardQuad_Metropolis(
        position, 65, 0x3f909090u, 1,
        0.75f, 0.0f,
        randomFloatRange_Metropolis(30.0f, 60.0f) * 0.017453292f);
}

/* n60StormShotDrawCallback_Metropolis  196 instructions
 * contract : advance the projectile phase, select a two- or six-layer draw
 *            path from the single-mission collision probe, and accumulate
 *            travel length toward a camera-facing flash
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the retail routine copies the probe point with lq/sq; the probe's
 *            radius is f12, and all billboard float lanes were decompiled wrong
 */
void n60StormShotDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    N60DrawVec4 probePoint;
    float phase;
    float angle;
    float accumulatedLength;
    int drawExpanded = 0;

    if (moby == 0 || moby->state == 0xfe || moby->state == 0xfd)
        return;

    pvars = (unsigned char *)moby->pVar;
    phase = angleAddWrapPi_Metropolis(
        *(float *)(pvars + 0x10), 0.017453292f);
    *(float *)(pvars + 0x10) = phase;

    probePoint = *(const N60DrawVec4 *)moby->position;
    probePoint.w = 0.5f;
    if (*g_missionCount == 1 &&
        playerProbeNearestActiveCollisionVolume_Metropolis(
            (const float *)&probePoint, 0, 12.0f) != -1) {
        drawExpanded = 1;
    }

    angle = angleAddWrapPi_Metropolis(phase * -1.5f, 0.0f);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 57, 0x207f7f7fu, 1,
        0.75f, 0.08f, angle);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 57, 0x207f7f7fu, 1,
        0.75f, 0.08f, phase * 0.5f);

    if (drawExpanded) {
        angle = angleAddWrapPi_Metropolis(phase * 2.5f, 0.0f);
        vaDrawBillboardQuad_Metropolis(
            moby->position, 57, 0x207f7f7fu, 1,
            0.75f, 0.08f, angle);
        vaDrawBillboardQuad_Metropolis(
            moby->position, 49, 0x10007fffu, 1,
            0.5f, 0.08f, phase * 0.5f);
        vaDrawBillboardQuad_Metropolis(
            moby->position, 49, 0x10007fffu, 1,
            0.5f, 0.08f, phase * -0.5f);
        vaDrawBillboardQuad_Metropolis(
            moby->position, 47, 0x507f7f7fu, 1,
            0.2f, 0.08f, randomAngleRadians_Metropolis());
    }

    if (*(int *)(pvars + 0x20) == 0)
        return;

    accumulatedLength = *(float *)(pvars + 0x24) +
        vecLength_Metropolis((const float *)(pvars + 0x00));
    *(float *)(pvars + 0x24) = accumulatedLength;
    if (g_n60StormShotFlashThreshold < accumulatedLength)
        n60StormShotDrawCameraFacingFlash_Metropolis(moby);
}
