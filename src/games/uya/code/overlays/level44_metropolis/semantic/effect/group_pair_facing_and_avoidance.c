/* 109d group pair-facing and avoidance-yaw selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecDistance_Metropolis(const float *a, const float *b);            /* 0x452068 */
extern float vaFastArcTan_Metropolis(float x, float y);                         /* 0x452570 */
extern float angleAbsDelta_Metropolis(float a, float b);                        /* 0x452ff0 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);               /* 0x452f08 */
extern float angleSubWrapPi_Metropolis(float angle, float delta);               /* 0x452f50 */
extern float effect109dGroupGetVehicleChildVectorLength_Metropolis(
    float currentYaw, void *moby, void *candidate);                             /* 0x40a900 */
extern int effect109dGroupVectorGateB_Metropolis(
    float radius, float currentYaw, const float *origin, const float *target);  /* 0x40a6e0 */
extern float effect109dGroupVectorGateA_Metropolis(
    float radius, float currentYaw, const float *origin, const float *target,
    int mode);                                                                  /* 0x40a638 */

extern float g_effect109dGroupPairRadius;       /* 0x247700 */
extern float g_effect109dPlayerAvoidRadius;     /* 0x2476a0 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_PVAR           0x0068
#define MOBY_OCLASS         0x00AA
#define MOBY_BSPHERE_RADIUS 0x000C
#define PLAYER_LOCAL_MOBY   0x2524

#define GROUP_COUNT         0x0000
#define GROUP_CHILDREN      0x0010
#define PV_DESIRED_YAW      0x02E4

static float effect109dChooseNearestOffsetYaw(
    float baseYaw, float currentYaw, float offset)
{
    float plus = angleAddWrapPi_Metropolis(baseYaw, offset);
    float minus = angleAddWrapPi_Metropolis(baseYaw, -offset);
    float plusDelta = angleAbsDelta_Metropolis(plus, currentYaw);
    float minusDelta = angleAbsDelta_Metropolis(minus, currentYaw);
    return minusDelta < plusDelta ? minus : plus;
}

/* effect109dGroupUpdate109fPairFacing  796 bytes / 199 instructions
 * contract : (void *groupMoby) -> void
 * confidence: high
 * matchable: unlikely -- the two child halves and four candidate-comparison blocks are duplicated
 * risks    : group-radius global meaning is inferred from use
 *
 * Requires at least two children and rejects the entire update if any child is not oClass 109f.
 * Only the first pair is then used. When their distance is below the group radius, each child whose
 * desired yaw lies within 90 degrees of the direct pair bearing is steered to the nearer of two
 * perpendicular-ish candidates: bearing ±90 degrees beyond radius/1.5, or bearing ±120 degrees
 * when closer. Ghidra loses the second float argument from every atan, add, and delta call.
 */
void effect109dGroupUpdate109fPairFacing_Metropolis(void *groupMobyPtr)
{
    unsigned char *groupMoby = (unsigned char *)groupMobyPtr;
    unsigned char *gp = *(unsigned char **)(groupMoby + MOBY_PVAR);
    int count = *(int *)(gp + GROUP_COUNT);
    unsigned char **children = (unsigned char **)(gp + GROUP_CHILDREN);
    unsigned char *a;
    unsigned char *b;
    float distance;
    float bearing;
    unsigned char *p;
    int i;

    if (count < 2) return;
    for (i = 0; i < count; ++i) {
        if (*(short *)(children[i] + MOBY_OCLASS) != 0x109F) return;
    }
    a = children[0];
    b = children[1];
    distance = vecDistance_Metropolis(
        (const float *)(a + MOBY_POSITION), (const float *)(b + MOBY_POSITION));
    if (!(distance < g_effect109dGroupPairRadius)) return;

    bearing = vaFastArcTan_Metropolis(
        *(float *)(b + MOBY_POSITION) - *(float *)(a + MOBY_POSITION),
        *(float *)(b + MOBY_POSITION + 4) - *(float *)(a + MOBY_POSITION + 4));
    p = *(unsigned char **)(a + MOBY_PVAR);
    if (angleAbsDelta_Metropolis(bearing, *(float *)(p + PV_DESIRED_YAW)) <
        1.57079637f) {
        float offset = distance > g_effect109dGroupPairRadius / 1.5f
            ? 1.57079637f : 2.09439516f;
        *(float *)(p + PV_DESIRED_YAW) = effect109dChooseNearestOffsetYaw(
            bearing, *(float *)(p + PV_DESIRED_YAW), offset);
    }

    bearing = vaFastArcTan_Metropolis(
        *(float *)(a + MOBY_POSITION) - *(float *)(b + MOBY_POSITION),
        *(float *)(a + MOBY_POSITION + 4) - *(float *)(b + MOBY_POSITION + 4));
    p = *(unsigned char **)(b + MOBY_PVAR);
    if (angleAbsDelta_Metropolis(bearing, *(float *)(p + PV_DESIRED_YAW)) <
        1.57079637f) {
        float offset = distance > g_effect109dGroupPairRadius / 1.5f
            ? 1.57079637f : 2.09439516f;
        *(float *)(p + PV_DESIRED_YAW) = effect109dChooseNearestOffsetYaw(
            bearing, *(float *)(p + PV_DESIRED_YAW), offset);
    }
}

/* effect109dGroupChooseAvoidanceYaw  580 bytes / 145 instructions
 * contract : (float currentYaw, void *moby, int *candidateList, void *player) -> float
 * confidence: high
 * matchable: unlikely -- branch-likely list upkeep and a deliberately discarded atan are retained
 * risks    : vector-gate return meanings remain structural
 *
 * A nearby player within the forward 180-degree half-plane produces the nearer ±90-degree detour,
 * returned relative to current yaw. Otherwise candidates live in the subsystem's count-at-zero,
 * array-at-`+0x10` layout. State values 254/255 clear entries. Retail computes and discards an
 * atan for every live candidate before applying the vehicle special case and the two vector gates.
 * All of these helpers have float lanes omitted by Ghidra.
 */
float effect109dGroupChooseAvoidanceYaw_Metropolis(
    float currentYaw, void *mobyPtr, int *candidateList, void *playerPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *player = (unsigned char *)playerPtr;
    int i;

    if (player != 0) {
        unsigned char *playerMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
        float bearing = vaFastArcTan_Metropolis(
            *(float *)(playerMoby + MOBY_POSITION) - *(float *)(moby + MOBY_POSITION),
            *(float *)(playerMoby + MOBY_POSITION + 4) - *(float *)(moby + MOBY_POSITION + 4));
        float delta = angleAbsDelta_Metropolis(bearing, currentYaw);
        float distance = vecDistance_Metropolis(
            (const float *)(moby + MOBY_POSITION),
            (const float *)(playerMoby + MOBY_POSITION));
        if (distance < g_effect109dPlayerAvoidRadius && delta < 1.57079637f) {
            float plus = angleAddWrapPi_Metropolis(bearing, 1.57079637f);
            float minus = angleSubWrapPi_Metropolis(bearing, 1.57079637f);
            float chosen = angleAbsDelta_Metropolis(currentYaw, plus) <
                           angleAbsDelta_Metropolis(currentYaw, minus)
                ? plus : minus;
            return angleSubWrapPi_Metropolis(chosen, currentYaw);
        }
    }

    for (i = 0; i < candidateList[0]; ++i) {
        unsigned char **slot = (unsigned char **)((unsigned char *)candidateList + 0x10 + i * 4);
        unsigned char *candidate = *slot;
        if (candidate == 0) continue;
        if (candidate[MOBY_STATE] >= 0xFE) {
            *slot = 0;
            continue;
        }
        (void)vaFastArcTan_Metropolis(
            *(float *)(candidate + MOBY_POSITION) - *(float *)(moby + MOBY_POSITION),
            *(float *)(candidate + MOBY_POSITION + 4) - *(float *)(moby + MOBY_POSITION + 4));
        if (*(short *)(candidate + MOBY_OCLASS) == 0x107C) {
            float vehicle = effect109dGroupGetVehicleChildVectorLength_Metropolis(
                currentYaw, moby, candidate);
            if (vehicle != 0.0f) return vehicle;
        }
        if (effect109dGroupVectorGateB_Metropolis(
                *(float *)(candidate + MOBY_BSPHERE_RADIUS) * 0.0009765625f,
                currentYaw, (const float *)(moby + MOBY_POSITION),
                (const float *)(candidate + MOBY_POSITION))) {
            return effect109dGroupVectorGateA_Metropolis(
                *(float *)(candidate + MOBY_BSPHERE_RADIUS) * 0.0009765625f,
                currentYaw, (const float *)(moby + MOBY_POSITION),
                (const float *)(candidate + MOBY_POSITION), 0);
        }
    }
    return 0.0f;
}
