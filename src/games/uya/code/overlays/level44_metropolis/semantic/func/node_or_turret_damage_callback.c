/* Node / anti-vehicle-turret target refresh and damage callback.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct NodeTurretQword {
    unsigned int word[4];
} NodeTurretQword;

extern int D_2412AC;                                      /* game tick, 0x2412ac */
extern float D_34F4D8[];                                 /* team resistance table */
extern float D_242AB0[4];                                /* effect anchor */

extern int randomIntMod_Metropolis(int modulus);          /* 0x474710 */
extern int nodeOrTurretHasQueuedTargetEvent_Metropolis(Moby *moby);/* 0x413478 */
extern int nodeOrTurretFindTargetUid_Metropolis(Moby *moby, int mode);/* 0x415448 */
extern int nodeOrTurretValidateOrFindTargetUid_Metropolis(Moby *moby);/* 0x415738 */
extern void nodeOrTurretQueueTargetEvent_Metropolis(Moby *moby, int uid);/* 0x4133d0 */
extern void mobyUpdateColorPulse_Metropolis(Moby *moby, void *pulse);/* 0x47a680 */
extern void *vaMobyGetDamageFunc_Metropolis(
    Moby *moby, int mask, int peek);                       /* 0x477090 */
extern float mobyEffectQueryStateValue_Metropolis(
    Moby *moby, void *damageRecord);                       /* 0x4770e8 */
extern void *vaGetDamager_Metropolis(void);                /* 0x4e0b50 */
extern float vecDistanceSquared_Metropolis(
    const float *a, const float *b);                       /* 0x4520d0 */
extern void mobyStartColorPulse_Metropolis(Moby *moby, void *pulse);/* 0x47a5b8 */
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);/* 0x4835a8 */
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05,
    int i06, int i07, int i08, int i09, int i10,
    int i11, int i12, int i13, int i14, int i15,
    int i16, int i17, int i18, int i19, int i20,
    int i21, int i22, int i23, int i24, int i25);          /* 0x3d9760 */
extern void effectEmitImpactBurst_Metropolis(
    float loA, float hiA, float loB, float hiB,
    float loC, float hiC, float loD, float hiD,
    Moby *moby, int count, const void *anchor, int alpha,
    int life, int i9, int i10, int i11, int stack0, int stack1);/* 0x47f8d0 */
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, Moby *moby);/* 0x4b78b0 */
extern int soundMarkHandleFlag40_Metropolis(int handle, const void *payload);/* 0x4b7c90 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);             /* 0x475180 */
extern int nodeOrTurretHasQueuedClearTargetEvent_Metropolis(Moby *moby);/* 0x4134a0 */
extern void nodeOrTurretQueueClearTargetEvent_Metropolis(Moby *moby);/* 0x413418 */

#define NODE_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define NODE_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define NODE_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define NODE_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

/* nodeOrTurretDamageCallback_Metropolis  292 instructions
 * contract : periodically refresh the network target, apply team/vtable/radius-
 *            gated damage, and emit/queue the destroyed transition at zero health
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail uses lq/sq plus MMI por for death temporaries; damager vtable
 *            slots, team indexes, and damage-record pointers are trusted
 */
void nodeOrTurretDamageCallback_Metropolis(Moby *moby, int masterMode)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *damageRecord;
    float damageAmount;

    if (masterMode != 0 || NODE_I32(pvars, 0x204) != 0)
        return;

    if (NODE_I32(pvars, 0x224) < D_2412AC &&
        ((D_2412AC & 7) ==
         (((int)(unsigned long)moby >> 8) & 7))) {
        int target;

        NODE_I32(pvars, 0x224) =
            D_2412AC + randomIntMod_Metropolis(15) + 30;
        if (!nodeOrTurretHasQueuedTargetEvent_Metropolis(moby)) {
            if (NODE_I32(pvars, 0x200) == -1)
                target = nodeOrTurretFindTargetUid_Metropolis(moby, 0);
            else
                target = nodeOrTurretValidateOrFindTargetUid_Metropolis(moby);
            if (target != NODE_I32(pvars, 0x200))
                nodeOrTurretQueueTargetEvent_Metropolis(moby, target);
        }
    }

    mobyUpdateColorPulse_Metropolis(moby, pvars + 0x70);
    damageRecord = (unsigned char *)vaMobyGetDamageFunc_Metropolis(
        moby, 0x10000, 0);
    damageAmount = mobyEffectQueryStateValue_Metropolis(moby, damageRecord);
    if (damageRecord == 0)
        return;

    if (NODE_I32(pvars, 0x22c) >= 0) {
        damageAmount -= damageAmount *
            D_34F4D8[NODE_I32(pvars, 0x22c)] * 0.7f;
    }

    if (NODE_I32(damageRecord, 0x20) != 0) {
        if (NODE_F32(pvars, 0x30) != 0.0f) {
            unsigned char *damager =
                (unsigned char *)vaGetDamager_Metropolis();
            int shouldApply = 0;

            if (damager != 0) {
                unsigned char *vtable =
                    (unsigned char *)NODE_PTR(damager, 0x14);
                int (*rejectsTeam)(void *, int) =
                    *(int (**)(void *, int))(vtable + 0x1c);

                if (rejectsTeam(damager, NODE_I32(pvars, 0x22c)) == 0) {
                    Moby *sourceMoby;
                    Moby *(*getMoby)(void *) =
                        *(Moby *(**)(void *))(vtable + 0x10);

                    shouldApply = 1;
                    sourceMoby = getMoby(damager);
                    if (NODE_I32(pvars, 0x230) != 0 && sourceMoby != 0) {
                        float radius = NODE_F32(pvars, 0x25c);
                        float otherRadius = NODE_F32(pvars, 0x250);

                        if (radius < otherRadius)
                            radius = otherRadius;
                        if (radius * radius < vecDistanceSquared_Metropolis(
                                sourceMoby->position, moby->position)) {
                            shouldApply = 0;
                        }
                    }
                }
            }

            if (shouldApply) {
                float health = NODE_F32(pvars, 0x30) - damageAmount;

                if (!(0.0f < health))
                    health = 0.0f;
                NODE_F32(pvars, 0x30) = health;
                NODE_U8(pvars, 0x77) = 200;
                mobyStartColorPulse_Metropolis(moby, pvars + 0x70);
            }
        }

        if (NODE_I32(damageRecord, 0x20) != 0 &&
            NODE_F32(pvars, 0x30) == 0.0f) {
            NodeTurretQword probePoint =
                *(const NodeTurretQword *)moby->position;

            probePoint.word[3] = 0x40600000u;
            if (playerProbeNearestActiveCollisionVolume_Metropolis(
                    (const float *)&probePoint, 0,
                    (float)(unsigned char)moby->updateDist) != -1) {
                unsigned int soundPayload[4] = {0, 0, 0, 0};
                int soundHandle;

                sharedEffectBurstCreate_Metropolis(
                    0.75f, 0.0f, 0.0f, 2.0f, moby->position,
                    0, 5, 5, 5, 5, 5, 0,
                    0, 1, 1, 0, 1, 1, 0x01010000, 0,
                    0x00388ef7, 0x000063f7, 0x00407fff, 0x000020ff,
                    0x00008fff, 0x003064ff, 0x7f60a0ff, 0x280000ff,
                    0x003064ff, 0);
                effectEmitImpactBurst_Metropolis(
                    3.0f, 6.0f, 3.0f, 6.0f,
                    -1.0f, -1.0f, 1.0f, 1.0f,
                    moby, 31, D_242AB0, 0xff,
                    180, 0, 0, 35, 0, 3);
                soundHandle = vaSoundMobyPlayFunc_Metropolis(
                    NODE_I32(pvars, 0x230) != 0 ? 1 : 5,
                    0, moby);
                soundPayload[2] = 0x3f800000u;
                soundMarkHandleFlag40_Metropolis(
                    soundHandle, soundPayload);
            }

            mobySetStateAndRememberPrevious_Metropolis(moby, 7, -1);
            if (!nodeOrTurretHasQueuedClearTargetEvent_Metropolis(moby))
                nodeOrTurretQueueClearTargetEvent_Metropolis(moby);
        }
    }

    *(unsigned char *)((unsigned char *)moby + 0xA8) = 0xFFu;
}
