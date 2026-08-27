/* 109d group membership tests, path-node collection, steering scale and the update core
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Task13QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task13QuadWord;

extern int   effectOClassIs109dGroup_Metropolis(int oClass);                 /* 0x409f48 */
extern void *effectFindNearestOClass166f_Metropolis(void *from);             /* 0x409f78 */
extern int   effect109dGroupCanAddChild_Metropolis(void *parentMoby, void *unused,
                                                   void *candidate);         /* 0x40a568 */
extern void  effect109dGroupCollectPathNodes_Metropolis(void *moby, int skipNearestBackfill);
extern void  effect109dGroupUpdateAll109fOffset_Metropolis(void *moby);      /* 0x40b5f8 */
extern void  effect109dGroupMaybeAverage109dPosition_Metropolis(void *moby); /* 0x40b848 */
extern int   effect109dInitRuntimeState_Metropolis(void);                    /* 0x3e6ef8 */
extern void  effectActorApplyDamageAndTimedState_Metropolis(void *moby, void *pulse,
                                                            int actorUid, int a, int b); /* 0x3e7640 */
extern void  effect109dProcessActorEvents_Metropolis(int actorUid, void *moby); /* 0x3e49f0 */
extern void  mobyRefreshEffectFacingVector_Metropolis(void *moby);           /* 0x476ed8 */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);  /* 0x4520d0 */
extern float vaFastArcTan_Metropolis(float dx, float dy);                    /* 0x452570 */
extern float angleAbsDelta_Metropolis(float a, float b);                     /* 0x452ff0 */
extern int   vaCollMobysSphereFix_Metropolis(float radius, const float *centre, int a,
                                             void *ignore, int b);           /* 0x444898 */
extern int   family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);   /* 0x52f6d8 */
extern void *family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *index); /* 0x52f710 */

extern void *vaCollMobyList_Metropolis[];   /* 0x25fa80 */
extern float vaGAME_CAMERA_Metropolis[4];   /* 0x24a040 */
extern float g_effect109dCandidateRadius;   /* 0x247708, gp-relative */
extern float g_effect109dSteeringScale;     /* 0x2476f8, gp-relative -- written here */
extern float g_effect109dSteeringBase;      /* 0x247770, gp-relative */
extern float g_effect109dSteeringPenalty;   /* 0x24776c, gp-relative */

#define MOBY_POSITION      0x0010
#define MOBY_STATE         0x0020   /* byte */
#define MOBY_DRAWN         0x0031   /* byte */
#define MOBY_MODEBITS      0x0034   /* halfword */
#define MOBY_PVAR          0x0068
#define MOBY_SHADOW_INDEX  0x006F   /* byte */
#define MOBY_OCLASS        0x00AA   /* short */

#define GPV_LIST_COUNT     0x0000
#define GPV_LINK_TARGET    0x0270   /* a 109f child's 109e partner */
#define GPV_LIST           0x0010

#define PV_PREV_TARGET     0x0080   /* quad */
#define PV_ANGLE_REF       0x0074
#define PV_OWNER           0x0008
#define PV_PATH_SCRATCH    0x0070
#define PV_COLOR_PULSE     0x0160
#define PV_GROUP_TAG       0x0264
#define PV_CREATE_UID      0x02AC
#define PV_QUEUED_COUNT    0x02FC
#define PV_QUEUED          0x0310

#define GROUP_TAG          0x0539
#define OCLASS_109D        0x109D
#define OCLASS_109E        0x109E
#define OCLASS_109F        0x109F
#define CANDIDATE_CAP      8

/* effect109dGroupCanAddChild  204 bytes / 51 instructions
 * contract : (Moby *parentMoby, void *unused, Moby *candidate) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE SECOND PARAMETER IS NEVER READ
 *
 * `$5` is set by the only caller (`effect109dGroupCollectNearbyCandidates` passes the sphere
 * centre moby) and this function never touches it. Ghidra names it `unused` and that is exactly
 * right -- but keep the parameter, because the caller marshals it and a two-argument signature
 * would change the call site.
 *
 * ## AN OCLASS IN THE GROUP TABLE BUT OUTSIDE 109d/109e/109f IS ACCEPTED WITHOUT ANY CHECK
 *
 *     bne $16,$2,0x40a61c        (not 0x109e, and already not 0x109d or 0x109f)
 *       addiu $2,$0,1            <- delay slot: return value 1
 *
 * `effectOClassIs109dGroup` scans a **five**-entry table (batch 109), so two of the five accepted
 * oclasses reach that `bne` and return **true immediately**, skipping the duplicate scan and the
 * 109e/109f pairing test entirely. Only the three named oclasses are actually vetted.
 *
 * Ghidra renders this as the comma expression `(bVar4 = true, sVar1 == 0x109e)`, which is the
 * delay slot showing through. It is not a decompiler artefact -- the early true is real.
 *
 * ## Two ways to be rejected
 *
 *   1. the candidate is already in the parent's list;
 *   2. the candidate is a `0x109e` and some existing `0x109f` child already points at it through
 *      its own pvar `+0x270`.
 *
 * The second is a *pairing* rule: one 109f may claim one 109e. It costs a pvar load and a
 * dereference per list entry, which is why the loop is as long as it is.
 *
 * ## The candidate's oclass is re-read from memory every iteration
 *
 * `$16` already holds `candidate->oClass` from the entry block, yet the loop does
 * `lh $2,170($17)` again on each pass. Nothing can have changed it -- there is no call inside the
 * loop -- so this is a plain missed optimisation that must be reproduced.
 *
 * The list bound is a **snapshot** taken before the loop (`$6`), the same convention as
 * `effect109dOwnerTargetListRemove` (batch 114), and the index increment sits in a non-likely
 * `bne` delay slot so it lands on both paths.
 */
int effect109dGroupCanAddChild_Metropolis(void *parentMoby, void *unused, void *candidate)
{
    unsigned char *cand = (unsigned char *)candidate;
    short oClass = *(short *)(cand + MOBY_OCLASS);
    unsigned char *pvars = *(unsigned char **)((unsigned char *)parentMoby + MOBY_PVAR);
    int count;
    void **list;
    int i;

    if (!effectOClassIs109dGroup_Metropolis(oClass)) {
        return 0;
    }
    if (oClass != OCLASS_109D && oClass != OCLASS_109F && oClass != OCLASS_109E) {
        return 1;   /* in the table, but not one of the three -- accepted unchecked */
    }

    count = *(int *)(pvars + GPV_LIST_COUNT);
    if (count <= 0) {
        return 1;
    }

    list = (void **)(pvars + GPV_LIST);
    i = 0;
    do {
        unsigned char *child = (unsigned char *)*list;

        if (child == cand) {
            return 0;
        }
        i++;
        if (*(short *)(cand + MOBY_OCLASS) == OCLASS_109E &&
            *(short *)(child + MOBY_OCLASS) == OCLASS_109F) {
            unsigned char *cpv = *(unsigned char **)(child + MOBY_PVAR);

            if (*(void **)(cpv + GPV_LINK_TARGET) == candidate) {
                return 0;
            }
        }
        list = list + 1;
    } while (i < count);

    return 1;
}

/* effect109dGroupCollectNearbyCandidates  224 bytes / 56 instructions
 * contract : (Moby *moby, void *outList, Moby *parentMoby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE OUTPUT LIST HAS THE SAME SHAPE AS A GROUP PVAR
 *
 * Count at `+0x00`, entries at `+0x10`, cap 8. That is the third independent sighting of the
 * `+0x00` count / `+0x10` array layout (after `effect109dGroupHasNearbySibling` in batch 113 and
 * `effect109dOwnerTargetListRemove` in batch 114), and here the caller supplies the buffer, so
 * the shape is a shared convention rather than one struct.
 *
 * The cap test is `(n + 1) < 8`, and the incremented count is stored **in the delay slot of the
 * branch that returns** -- so the eighth entry is counted before the early exit. The list can
 * therefore come back exactly full, never overfull.
 *
 * Contrast `effect109dGroupCollectPathNodes` below, which writes the *same* kind of array with
 * **no cap at all**.
 *
 * ## The count is zeroed in a `blez` delay slot
 *
 * `sw $0,0($16)` sits in the delay slot of the "no mobys found" branch, so `outList[0] = 0` lands
 * on both paths. An empty sphere query still leaves a valid empty list.
 *
 * ## The radius is a float argument Ghidra printed as an integer
 *
 * `lwc1 $f12,-2616($28)` ($gp = 0x248140, so `0x247708`) is loaded into the *first float*
 * register before `vaCollMobysSphereFix`, and the export shows `uRam00247708` sitting in the
 * integer argument list. Read it as `(float radius, const float *centre, ...)`.
 *
 * The result list `vaCollMobyList_Metropolis` at `0x25fa80` is a bare literal built with
 * `lui`+`addiu`, and each candidate is re-loaded from it twice per iteration -- once for the
 * `effect109dGroupCanAddChild` call and once for the store.
 */
void effect109dGroupCollectNearbyCandidates_Metropolis(void *moby, void *outList, void *parentMoby)
{
    unsigned char *m = (unsigned char *)moby;
    int found = vaCollMobysSphereFix_Metropolis(g_effect109dCandidateRadius,
                                                (const float *)(m + MOBY_POSITION),
                                                0, moby, 0);
    void **src = vaCollMobyList_Metropolis;
    void **dst = (void **)((unsigned char *)outList + GPV_LIST);
    int i = 0;

    *(int *)outList = 0;
    if (found <= 0) {
        return;
    }

    do {
        if (effect109dGroupCanAddChild_Metropolis(parentMoby, moby, *src)) {
            int n = *(int *)outList;

            dst[n] = *src;
            *(int *)outList = n + 1;
            if (n + 1 >= CANDIDATE_CAP) {
                return;
            }
        }
        i++;
        src = src + 1;
    } while (i < found);
}

/* effect109dGroupCollectPathNodes  224 bytes / 56 instructions
 * contract : (Moby *moby, int skipNearestBackfill) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the backfill's double dereference `*(int *)(*(int **)(object + 0x90))` is read
 *            straight off the assembly; what the pointed-at word is, is not visible here
 *
 * ## THE QUEUE IS FILLED WITH NO BOUND AT ALL
 *
 *     queued[pvars[+0x2fc]] = object;
 *     pvars[+0x2fc] = pvars[+0x2fc] + 1;
 *
 * -- inside `do { ... } while (true)`. There is no cap, no array-length test, nothing. The loop
 * ends only when `family2ObjectNextDeferredCreateSlotObject` runs out of entries or hands back an
 * entry whose object pointer at `+0x1c` is null.
 *
 * The companion `effect109dGroupCollectNearbyCandidates` above caps the identical shape at eight.
 * Whatever bounds this one lives in the deferred-create slot, not in this function. **If a slot
 * can hold more objects than the array at `+0x310` has room for, this overruns the pvars.**
 * Recorded as a hazard, not fixed.
 *
 * The backfill index `$18` is likewise unbounded: it walks
 * `nearest->pVar[+0x70 + i * 4]` with no test.
 *
 * ## THE BACKFILL DEPENDS ON A 9999-UNIT RANGE CAP TWO FUNCTIONS AWAY
 *
 * `effectFindNearestOClass166f` (batch 113) seeds its best distance at 9999.0 and returns null
 * when nothing is closer. Here a null `nearest` silently disables the entire backfill branch --
 * the queue is still built, but nothing is written into the 166f moby. So a group standing more
 * than 9999 units from its 166f anchor collects its path nodes and posts none of them, with no
 * error anywhere.
 *
 * ## `skipNearestBackfill` is tested per iteration, not once
 *
 * `bnezl $21, ...` sits inside the loop. Reading it once into a flag above the loop would emit
 * different code.
 *
 * ## The loop head is fed by a branch-likely delay slot
 *
 *     bnezl $3,0x40a070
 *       lw $2,764($16)        <- reloads the queue count for the next iteration
 *
 * The `sll $2,$2,0x2` at the top of the loop consumes a value loaded by the branch that jumped
 * there. The first iteration is entered by an unconditional `b` that skips the head entirely, so
 * every pass through `0x40a070` has its count preloaded. That coupling is why the count is
 * re-read three times in the body.
 *
 * ## The nearest moby is captured in a `jal` delay slot
 *
 * `daddu $17,$2,$0` is the delay slot of the `family2ObjectFindDeferredCreateSlotByUid` call, so
 * it saves the *previous* call's return before the new one lands. Read the delay slot before
 * assuming which call a `$2` belongs to.
 */
void effect109dGroupCollectPathNodes_Metropolis(void *moby, int skipNearestBackfill)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    void **queued = (void **)(pvars + PV_QUEUED);
    unsigned char *nearest;
    int slot;
    int index = 0;
    int backfill = 0;
    void *entry;

    *(int *)(pvars + PV_QUEUED_COUNT) = 0;
    nearest = (unsigned char *)effectFindNearestOClass166f_Metropolis(moby);
    slot = family2ObjectFindDeferredCreateSlotByUid_Metropolis(*(int *)(pvars + PV_CREATE_UID));

    for (;;) {
        unsigned char *object;

        entry = family2ObjectNextDeferredCreateSlotObject_Metropolis(slot, &index);
        if (entry == 0) {
            return;
        }
        object = *(unsigned char **)((unsigned char *)entry + 0x1C);
        if (object == 0) {
            return;
        }

        queued[*(int *)(pvars + PV_QUEUED_COUNT)] = object;   /* no bound */

        if (nearest != 0 && skipNearestBackfill == 0) {
            unsigned char *npv = *(unsigned char **)(nearest + MOBY_PVAR);
            int *node = *(int **)(object + 0x90);

            *(int *)(npv + PV_PATH_SCRATCH + backfill * 4) = *node;
            backfill++;
        }

        *(int *)(pvars + PV_QUEUED_COUNT) = *(int *)(pvars + PV_QUEUED_COUNT) + 1;
        index = index + 1;
    }
}

/* effect109dGroupUpdateSteeringScale  204 bytes / 51 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A UNIT BUG: A RADIAN CONSTANT COMPARED AGAINST A VALUE ALREADY IN DEGREES
 *
 *     $f20 = angle * 180.0 / 3.1415927;     <- radians -> degrees
 *     $f0  = 0x3f860a92 = 1.0471976;        <- that is pi/3, i.e. 60 degrees, in RADIANS
 *     if (1.0471976 < $f20) ...
 *
 * The threshold was plainly meant to be sixty degrees. Because the left-hand side was converted
 * to degrees first, the effective gate is **1.047 degrees** -- about 0.018 rad, some fifty-seven
 * times tighter than intended. The steering penalty therefore fires on almost any heading change
 * at all rather than only on sharp turns.
 *
 * This is a genuine defect in the ROM. Reproduce it. It is the sixth in the running list (four in
 * `va`, one in `effect109dPruneInactiveQueuedChildren`).
 *
 * ## TWO MORE GHIDRA FLOAT-ARGUMENT DROPS, BACK TO BACK
 *
 * The export shows `vaFastArcTan_Metropolis(a - b)` and `angleAbsDelta_Metropolis(fVar2)` --
 * one argument each. The assembly sets **two** in both cases:
 *
 *     sub.s $f13,$f13,$f0    /  sub.s $f12,$f12,$f1   ->  vaFastArcTan(dx, dy)
 *     lwc1  $f13,116($17)    /  mov.s $f12,$f0        ->  angleAbsDelta(angle, pvars[+0x74])
 *
 * So the first is an atan2 over the (x, y) delta between the owner's target position and the
 * remembered previous one, and the second measures that heading against a stored reference angle.
 * Reading either as one-argument makes the whole function incomprehensible.
 *
 * ## The penalty write happens on both paths, from one register
 *
 *     bc1f 0x40b5c8
 *       lwc1 $f0,-2512($28)      <- non-likely: the base value is loaded either way
 *     lwc1 $f1,-2516($28)
 *     mul.s $f0,$f0,$f1          <- only on the "turned too far" path
 *     swc1 $f0,-2632($28)
 *
 * `g_effect109dSteeringScale` (`0x2476f8`) is set to the base (`0x247770`) normally and to
 * `base * penalty` (`0x24776c`) when the gate fires. One store, two values -- do not split it
 * into two stores.
 *
 * ## The two sub-updates run between the measurement and the decision
 *
 * `effect109dGroupUpdateAll109fOffset` and `effect109dGroupMaybeAverage109dPosition` are called
 * *after* `$f20` is computed and *before* it is tested. They see the old steering scale. Moving
 * either call changes what they read.
 *
 * ## The remembered target is refreshed with a single quad move
 *
 * `lq $3,16($4)` / `sq $3,128($17)` copies the owner's target vector into `pvars[+0x80]`, and the
 * owner chain (`pvars[+0x08]` then `+0x2524`) is **re-walked** afterwards rather than cached
 * across the two calls. The register restores are interleaved between the `lq` and the `sq`.
 */
void effect109dGroupUpdateSteeringScale_Metropolis(void *moby)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    unsigned char *owner = *(unsigned char **)(pvars + PV_OWNER);
    const float *target = (const float *)(*(unsigned char **)(owner + 0x2524) + 0x10);
    float angle;
    float degrees;

    angle = vaFastArcTan_Metropolis(target[0] - *(float *)(pvars + PV_PREV_TARGET + 0),
                                    target[1] - *(float *)(pvars + PV_PREV_TARGET + 4));
    angle = angleAbsDelta_Metropolis(angle, *(float *)(pvars + PV_ANGLE_REF));
    degrees = (angle * 180.0f) / 3.1415927f;

    effect109dGroupUpdateAll109fOffset_Metropolis(moby);
    effect109dGroupMaybeAverage109dPosition_Metropolis(moby);

    if (1.0471976f < degrees) {
        g_effect109dSteeringScale = g_effect109dSteeringBase * g_effect109dSteeringPenalty;
    } else {
        g_effect109dSteeringScale = g_effect109dSteeringBase;
    }

    owner = *(unsigned char **)(pvars + PV_OWNER);
    *(Task13QuadWord *)(pvars + PV_PREV_TARGET) =
        *(const Task13QuadWord *)(*(unsigned char **)(owner + 0x2524) + 0x10);
}

/* effect109dUpdateCore  228 bytes / 57 instructions
 * contract : (Moby *moby, int actorUid) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT SETS THE MODE BIT THAT `effect109dReleaseAndDetach` CLEARS
 *
 * `moby->modeBits |= 0x1000` happens on **every** call, unconditionally, in a `beqz` delay slot.
 * `effect109dReleaseAndDetach` (batch 114) clears exactly that bit with `andi 0xefff`. So the
 * release only takes effect if the update stops running for this moby -- if both keep firing, the
 * bit is back within a frame. Whichever unhooks the update is the real terminator; the `andi` is
 * not.
 *
 * ## Ghidra dropped the fifth integer argument again
 *
 *     $4 = moby   $5 = pvars+0x160   $6 = actorUid   $7 = 0   $8 = 0
 *
 * The export shows four arguments to `effectActorApplyDamageAndTimedState`. `$8` is the fifth.
 * That is now three separate sightings of the "stops at `$7`" failure in two batches.
 *
 * ## The distance gate is squared -- the radius is 16, not 256
 *
 * `vecDistanceSquared(vaGAME_CAMERA, &moby->position) < 256.0` is a **16-unit** radius. Inside it
 * the facing vector is refreshed and `shadowIndex` is forced to 15; outside, neither happens.
 * Both are skipped entirely when `moby->drawn` (`+0x31`) is zero, so an undrawn moby keeps a
 * stale facing vector and whatever shadow index it had.
 *
 * The camera is a bare literal at `0x24a040`, built with `lui`+`addiu` in the `jal` delay slot.
 *
 * ## The one-time init runs on state 0 only, and can abort the whole update
 *
 *     if (moby->state == 0) {
 *         if (effect109dInitRuntimeState() != 0) return 1;      <- $2 = 1 set in the delay slot
 *         if (pvars[+0x264] == 0x539) effect109dGroupCollectPathNodes(moby, 0);
 *     }
 *
 * `effect109dInitRuntimeState` takes no arguments -- the `jal`'s delay slot is a bare `nop` -- so
 * whatever it initialises, it finds through globals. A non-zero return means "not ready" and this
 * function returns 1 without touching the mode bits or the actor events; every other path returns
 * 0.
 *
 * The `addiu $2,$0,1` that produces that 1 sits in the delay slot of the branch that uses it, so
 * on the continue path `$2` is written and then immediately clobbered.
 *
 * Note the group-tag test uses a branch-likely whose delay slot loads `modeBits` -- the value the
 * *other* path also needs -- which is why `lhu $2,52($16)` appears twice for one logical read.
 */
int effect109dUpdateCore_Metropolis(void *moby, int actorUid)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *pvars = *(unsigned char **)(m + MOBY_PVAR);
    unsigned short mode;

    if (m[MOBY_STATE] == 0) {
        if (effect109dInitRuntimeState_Metropolis() != 0) {
            return 1;
        }
        if (*(int *)(pvars + PV_GROUP_TAG) == GROUP_TAG) {
            effect109dGroupCollectPathNodes_Metropolis(moby, 0);
        }
    }

    mode = *(unsigned short *)(m + MOBY_MODEBITS);
    *(unsigned short *)(m + MOBY_MODEBITS) = (unsigned short)(mode | 0x1000);

    if (m[MOBY_DRAWN] != 0) {
        if (vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis,
                                          (const float *)(m + MOBY_POSITION)) < 256.0f) {
            mobyRefreshEffectFacingVector_Metropolis(moby);
            m[MOBY_SHADOW_INDEX] = 15;
        }
    }

    effectActorApplyDamageAndTimedState_Metropolis(moby, pvars + PV_COLOR_PULSE, actorUid, 0, 0);
    effect109dProcessActorEvents_Metropolis(actorUid, moby);
    return 0;
}
