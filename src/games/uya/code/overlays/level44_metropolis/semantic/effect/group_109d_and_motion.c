/* 109d group helpers, motion queries and small draw wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecDot3_Metropolis(const float *a, const float *b);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float vaFastArcTan_Metropolis(float x);
extern void effectMotionTransformVectorToMobyLocal_Metropolis(void *moby, float *out,
                                                              const float *v, void *ctx);
extern void effectOClass0ea7DrawEffectTex_Metropolis(float scale, const float *pos,
                                                     unsigned int a, unsigned int b,
                                                     void *moby);
extern void effect109dGroupAverage109dPosition_Metropolis(void *moby);
extern int vaCollsphereFix_Metropolis(float radius, const float *point, int mask,
                                      void *moby);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern int effect109dGroupStartCooldown_Metropolis(unsigned char *moby);
extern void effectPathVisualDrawCore_Metropolis(void *moby, const float *point);

extern void *g_effect109dGroupList[8];   /* 0x2495c0 */
extern int g_motionAnchorMode;           /* 0x242b40 */
extern float g_motionAnchorA[];          /* 0x2482d0 */
extern float g_motionAnchorB[];          /* 0x242b50 */

#define MOBY_POSITION  0x0010
#define MOBY_STATE_TMR 0x0096
#define MOBY_SCALE     0x00A0
#define MOBY_OCLASS    0x00AA
#define MOBY_PVAR      0x0068

#define PV_CHILD_COUNT   0x0000
#define PV_CHILD_ARRAY   0x0010
#define PV_OWNER_HANDLE  0x0004
#define PV_STATE_TIMER   0x0000
#define PV_SHORT_TIMER   0x00FE
#define PV_PRIMARY_SEL   0x0004
#define PV_AVG_WHEN_FULL 0x0008
#define PV_GROUND_LO     0x0070
#define PV_GROUND_HI     0x0074
#define PV_CHILD_TAG     0x0264

/* effect109dGroupChooseVectorSide  10 instructions
 * contract : (const float *a, const float *b) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two vector arguments are passed straight through to `vecDot3` and Ghidra
 *            drops them from the signature
 *
 * ## THE SIGN IS INVERTED RELATIVE TO THE DOT PRODUCT
 *
 * `return (dot >= 0.0) ? -1 : 1;` -- a **non-negative** dot yields `-1`. So "same side"
 * maps to the negative return, which is the opposite of the obvious convention and is easy
 * to get backwards when reading a caller.
 *
 * Zero maps to `-1` as well, because the test is `>=`.
 */
int effect109dGroupChooseVectorSide_Metropolis(const float *a, const float *b)
{
    return (vecDot3_Metropolis(a, b) >= 0.0f) ? -1 : 1;
}

/* effectMotionGetMobyLocalVectorYaw  14 instructions
 * contract : (void *moby, const float *v, void *ctx) -> float
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the return value is `vaFastArcTan`'s, in `$f0`; Ghidra types the function `void`
 *            and drops it -- the same failure class as `weaponPickup1af3PlayerAnchorPassesProbe`
 *
 * ## THE TRANSFORM IS DONE IN PLACE, SOURCE AND DESTINATION THE SAME BUFFER
 *
 * `effectMotionTransformVectorToMobyLocal(moby, buf, buf, ctx)` -- the incoming vector is
 * copied to the stack first and then transformed onto itself. Its sibling
 * `effectMotionGetLocalZComponent` (batch 109) passes a separate output buffer instead.
 *
 * ## Only the x component reaches the arctangent
 *
 * `vaFastArcTan(buf[0])` -- a one-argument arctangent on x alone, not `atan2(z, x)`. So the
 * "yaw" this returns is not a full-circle angle.
 */
float effectMotionGetMobyLocalVectorYaw_Metropolis(void *moby, const float *v, void *ctx)
{
    float local[4];

    local[0] = v[0];
    local[1] = v[1];
    local[2] = v[2];
    local[3] = v[3];
    effectMotionTransformVectorToMobyLocal_Metropolis(moby, local, local, ctx);
    return vaFastArcTan_Metropolis(local[0]);
}

/* effectOClass0ea7DrawCallback  15 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A forwarder that scales by a literal **90.0** and reads two pvar words at `+0x40`/`+0x44`.
 * The moby is passed as both the position source and the last argument, so the callee gets it
 * twice.
 */
void effectOClass0ea7DrawCallback_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);

    effectOClass0ea7DrawEffectTex_Metropolis(
        *(float *)(moby + MOBY_SCALE) * 90.0f,
        (const float *)(moby + MOBY_POSITION),
        *(unsigned int *)(pvar + 0x40), *(unsigned int *)(pvar + 0x44), moby);
}

/* effect109dGroupMaybeAverage109dPosition  19 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE CHILD COUNT IS TESTED TWICE, FOR TWO DIFFERENT REASONS
 *
 *     if (primarySelector != 0
 *         && (childCount == 5 || averageWhenFull == 1)
 *         && childCount != 0)
 *
 * The first test asks whether the group is **full** (five children); the second asks whether
 * it is **non-empty**. When `averageWhenFull` is set the first disjunct is bypassed and only
 * the emptiness check applies -- so that flag turns "average when full" into "average whenever
 * there is anything to average", which is the opposite of what its name suggests.
 *
 * Five matches the five-entry oclass table `effectOClassIs109dGroup` scans (batch 109).
 */
void effect109dGroupMaybeAverage109dPosition_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);

    if (*(int *)(pvar + PV_PRIMARY_SEL) != 0
        && (*(int *)(pvar + PV_CHILD_COUNT) == 5
            || *(int *)(pvar + PV_AVG_WHEN_FULL) == 1)
        && *(int *)(pvar + PV_CHILD_COUNT) != 0) {
        effect109dGroupAverage109dPosition_Metropolis(moby);
    }
}

/* effect109dProbeAdjustedGroundPoint  20 instructions
 * contract : (unsigned char *moby, const float *point) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## CORRECTED (batch 112): IT RETURNS `!collision`, NOT VOID
 *
 * The tail is `jal vaCollsphereFix` then `sltiu $2, $2, 1` -- so the callee's result is
 * **inverted** into a boolean and returned. An earlier pass typed this `void`, following
 * Ghidra; `effect109dDampVerticalGroundOffset` uses the return to decide whether to roll back
 * its damp, which is what exposed it.
 *
 * `sltiu $2, $2, 1` is `$2 == 0`, so the function returns **true when the sphere hit
 * nothing**. The same dropped-return failure class as batch 67.
 *
 * ## THE PROBE POINT IS RAISED BY THE SUM OF TWO PVAR FIELDS, THEN THE SPHERE USES ONE
 *
 *     z += pvar[0x74] + pvar[0x70];
 *     vaCollsphereFix(pvar[0x70], point, 0x10, moby);
 *
 * `+0x70` is both a radius and half of the lift, so raising the point by the radius and then
 * testing a sphere of that radius puts the sphere's *bottom* at `z + pvar[0x74]`. That is the
 * standard way to probe downward without the sphere starting inside the floor.
 *
 * ## The quad is copied then partly overwritten
 *
 * All sixteen bytes are moved to the stack and only `z` is modified -- so `w` travels along
 * untouched, as in `weaponPickup1af3PlayerAnchorPassesProbe` (which instead forces `w` to 1.0).
 */
int effect109dProbeAdjustedGroundPoint_Metropolis(unsigned char *moby, const float *point)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    float probe[4];

    probe[0] = point[0];
    probe[1] = point[1];
    probe[2] = point[2];
    probe[3] = point[3];
    probe[2] = probe[2] + *(float *)(pvar + PV_GROUND_HI)
               + *(float *)(pvar + PV_GROUND_LO);

    return vaCollsphereFix_Metropolis(*(float *)(pvar + PV_GROUND_LO), probe, 0x10, moby)
           == 0;
}

/* effect109aTickTimers  21 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THREE TIMERS, TWO DIRECTIONS, THREE WIDTHS
 *
 *     vaFastDecTimeInt(&pvar->stateTimer)      -- int,   counts DOWN
 *     vaFastDecTimeShort(&pvar->shortTimer254) -- short, counts DOWN
 *     if (moby->stateTimer != -1) moby->stateTimer++;  -- short, counts UP
 *
 * The two decrementing calls have three-valued returns (batch 73) and **both are discarded**.
 * The third is the up-counting idiom from `effect109dTickMoby96Timer` (batch 109), inlined
 * here rather than called.
 *
 * So one function ticks a pvar countdown, a pvar short countdown, and a moby age, and cares
 * about none of their edges.
 */
void effect109aTickTimers_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);

    vaFastDecTimeInt_Metropolis((int *)(pvar + PV_STATE_TIMER));
    vaFastDecTimeShort_Metropolis((short *)(pvar + PV_SHORT_TIMER));

    if (*(short *)(moby + MOBY_STATE_TMR) != -1) {
        *(short *)(moby + MOBY_STATE_TMR) = *(short *)(moby + MOBY_STATE_TMR) + 1;
    }
}

/* effectMotionDistanceToAnchor  22 instructions
 * contract : (const float *position) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE TWO MODES USE DIFFERENT ANCHORS *AND* OPPOSITE SENSES
 *
 *     mode == 0 : distance(position, anchorA)
 *     mode != 0 : 100.0 - distance(position, anchorB)
 *
 * One returns a distance and the other returns a *remaining* distance from a 100-unit budget,
 * so the value crosses zero in opposite directions as the object moves. Any caller comparing
 * the result against a threshold behaves inversely between the two modes.
 *
 * The two anchors are unrelated addresses (`0x2482d0` and `0x242b50`), not two entries of one
 * table.
 */
float effectMotionDistanceToAnchor_Metropolis(const float *position)
{
    if (g_motionAnchorMode == 0) {
        return vecDistance_Metropolis(position, g_motionAnchorA);
    }
    return 100.0f - vecDistance_Metropolis(position, g_motionAnchorB);
}

/* effect109dStartCooldownForOwnerHandle  24 instructions
 * contract : (int ownerHandle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Finds the group moby whose pvar `+0x04` matches and starts its cooldown.
 *
 * ## THE LIST IS EIGHT ENTRIES BUT THE GROUP CAPACITY IS FIVE
 *
 * `0x2495c0` holds up to eight group mobys, while a group holds five children
 * (`effect109dGroupMaybeAverage109dPosition`). Two different bounds in one subsystem.
 *
 * ## The counter is incremented before the match test
 *
 * The same shape as `effectChildListIsFull` and `effectOClassIs109dGroup` -- three functions
 * in this cluster share it, so it is the local idiom for a bounded scan.
 *
 * ## A null slot is skipped rather than terminating the scan
 *
 * So the list may be sparse, unlike the child list where `effectChildListIsFull` treats the
 * first null as proof of space.
 */
int effect109dStartCooldownForOwnerHandle_Metropolis(int ownerHandle)
{
    unsigned char *moby;
    int i = 0;

    for (;;) {
        moby = (unsigned char *)g_effect109dGroupList[i];
        i++;
        if (moby != 0
            && *(int *)(*(unsigned char **)(moby + MOBY_PVAR) + PV_OWNER_HANDLE)
                   == ownerHandle) {
            break;
        }
        if (i > 7) {
            return 0;
        }
    }
    return effect109dGroupStartCooldown_Metropolis(moby);
}

/* effect109dGroupFindChildByOClass  25 instructions
 * contract : (unsigned char *moby, short oClass) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE `oClass` PARAMETER IS COMPARED TWICE -- ONCE AGAINST THE CHILD, ONCE AGAINST 0x109d
 *
 *     if (child->oClass == oClass && oClass == 0x109d && child->pvar[0x264] == 0x539)
 *
 * The second conjunct tests the *parameter*, not the child, so the function can only ever
 * succeed for `oClass == 0x109d`. Passing anything else scans the whole list and returns null.
 *
 * That makes the parameter effectively a no-op, and the third test -- a tag word of `0x539`
 * in the child's pvar -- is the real selector.
 *
 * ## The child count is read once and used as both the guard and the bound
 *
 * `iVar1 = pvar[0]` before the loop, so a child added during the scan is not seen.
 */
void *effect109dGroupFindChildByOClass_Metropolis(unsigned char *moby, short oClass)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    int count = *(int *)(pvar + PV_CHILD_COUNT);
    void **children = (void **)(pvar + PV_CHILD_ARRAY);
    unsigned char *child;
    int i = 0;

    if (count <= 0) {
        return 0;
    }
    do {
        child = (unsigned char *)children[i];
        i++;
        if (*(short *)(child + MOBY_OCLASS) == oClass
            && oClass == 0x109D
            && *(int *)(*(unsigned char **)(child + MOBY_PVAR) + PV_CHILD_TAG) == 0x539) {
            return child;
        }
    } while (i < count);
    return 0;
}

/* effectPathVisualDeferredDraw  10 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT DEREFERENCES THE PVAR POINTER TWICE
 *
 * `**(undefined1 (**) [16])(moby + 0x68)` -- the pvar's *first word* is itself a pointer, and
 * the quad is loaded from there. So the path visual keeps its point by reference rather than
 * inline, and this copies it to the stack before forwarding.
 */
void effectPathVisualDeferredDraw_Metropolis(unsigned char *moby)
{
    const float *src = *(const float **)(*(unsigned char **)(moby + MOBY_PVAR));
    float point[4];

    point[0] = src[0];
    point[1] = src[1];
    point[2] = src[2];
    point[3] = src[3];

    effectPathVisualDrawCore_Metropolis(moby, point);
}
