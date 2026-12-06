/* 109d child detach, owner target-list removal and the release path (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Task13QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task13QuadWord;

extern void  effectActorShowTargetingPopup_Metropolis(void *moby, int positive);      /* 0x3e2f18 */
extern void  effect109dRefreshOwnerTargetLists_Metropolis(void);                      /* 0x3e30d8 */
extern void  effect109dGroupCollectPathNodes_Metropolis(void *moby, int mode);        /* 0x40a020 */
extern void  effect109dPromoteNextSiblingOnRelease_Metropolis(void *moby);            /* 0x3e7568 */
extern void  effect109dOwnerTargetListRemove_Metropolis(void *moby, int ownerHandle); /* 0x3e6700 */
extern void  mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out); /* 0x46bb60 */
extern void  mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int b);   /* 0x474e40 */
extern void  soundStopHandlesForOwner_Metropolis(void *moby, int mode);               /* 0x4b74c8 */
extern void  vaSoundPlayByOClassFunc_Metropolis(int sound, int a, void *moby, int oClass); /* 0x4b7958 */
extern void *vaGetMissionDef_Metropolis(int index);                                   /* 0x4dfbe8 */
extern void *vaFindPlayerByHandle_Metropolis(int handle);                             /* 0x4dfc60 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                       /* 0x531000 */
extern int   family2ObjectBuildPacketHeader_Metropolis(int kind, unsigned long long id,
                                                       int tag, int size, void *packet); /* 0x530fc8 */
extern int   family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);            /* 0x52f6d8 */
extern void *family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *index); /* 0x52f710 */
extern void  effectEmitImpactBurst_Metropolis(float loA, float hiA, float loB, float hiB,
                                              float loC, float hiC, float loD, float hiD,
                                              void *moby, int a, const void *anchor, int b,
                                              int c, int d, int e, int f, int g, int h); /* 0x47f8d0 */

extern int   g_effectQueuedScreenSpriteCount; /* 0x253e40 */
extern void *g_effect109dOwners[8];           /* 0x2495c0 */
extern int  *g_vaMissionDefCount;             /* 0x2412a0 -- a POINTER to the count */
extern int   g_family2PacketTag;              /* 0x1a5f78 */
extern unsigned char g_effectDefaultAnchor[]; /* 0x242ab0 */

#define MOBY_POSITION      0x0010
#define MOBY_STATE         0x0020   /* byte */
#define MOBY_MODEBITS      0x0034   /* halfword */
#define MOBY_ANIMSEQ       0x0043   /* byte */
#define MOBY_PVAR          0x0068
#define MOBY_COLLDATA      0x0098

/* small ("group") pvars */
#define GPV_LIST_COUNT     0x0000
#define GPV_OWNER_HANDLE   0x0004
#define GPV_LIST           0x0010

/* large ("109d") pvars */
#define PV_GROUP_TAG       0x0264   /* == 0x539 marks a group leader */
#define PV_FIELD_29C       0x029C
#define PV_CREATE_UID      0x02AC
#define PV_QUEUED_COUNT    0x02FC
#define PV_DETACH_FLAG     0x0300
#define PV_OWNER_HANDLE    0x0304
#define PV_QUEUED          0x0310
#define PV_FIELD_354       0x0354
#define PV_DETACH_POSITION 0x0360
#define PV_FLAG_33C        0x033C   /* byte */
#define PV_FLAG_33D        0x033D   /* byte */

#define GROUP_TAG          0x0539
#define NO_CREATE_UID      0xFF
#define OWNER_TABLE_SLOTS  8

/* effect109dFunctionMapUpdateNoOp   8 bytes / 2 instructions
 * effect1a1bFunctionMapUpdateNoOp   8 bytes / 2 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE NINTH AND TENTH MEMBERS OF THE DUPLICATED-FUNCTION SET
 *
 * `jr $31; nop` twice, at `0x3e5948` and `0x3e93b0`. Two distinct addresses holding the identical
 * two instructions, because two different oclass function maps each need their own update slot
 * and neither could share one. Do not collapse them into a single symbol: the function-map tables
 * hold their addresses, so a byte-exact build must emit both.
 *
 * The parameter is declared and unread -- these exist to satisfy a table slot's signature.
 */
void effect109dFunctionMapUpdateNoOp_Metropolis(void *moby)
{
}

void effect1a1bFunctionMapUpdateNoOp_Metropolis(void *moby)
{
}

/* effectClearQueuedScreenSprites  12 bytes / 3 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE STORE IS IN THE `jr` DELAY SLOT
 *
 *     lui $2,0x25
 *     jr  $31
 *       sw $0,15936($2)     <- 0x253e40 = 0
 *
 * The whole function body executes *after* the return has been issued. That is normal MIPS, but
 * it is the smallest possible illustration of why the delay slot belongs to the instruction above
 * it: a reconstruction that emits the store before the `jr` produces four instructions, not
 * three.
 *
 * Only the count is cleared -- the sprite array itself is left holding stale entries.
 */
void effectClearQueuedScreenSprites_Metropolis(void)
{
    g_effectQueuedScreenSpriteCount = 0;
}

/* effectActorShowPositiveTargetingPopup  28 bytes / 7 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## GCC DID NOT TAIL-CALL IT
 *
 * A one-argument wrapper that supplies `1`. It builds a 16-byte frame, saves and restores `$31`
 * around the call, and the `addiu $5,$0,1` lives in the `jal` delay slot. A `j` would have done
 * -- the compiler at this optimisation level does not convert the tail call, and the same shape
 * shows up on every thin wrapper in the overlay (`effectOClass0307CreateAtDefaultAnchor`,
 * batch 109). Emit the frame.
 */
void effectActorShowPositiveTargetingPopup_Metropolis(void *moby)
{
    effectActorShowTargetingPopup_Metropolis(moby, 1);
}

/* effect109dBlendAnimIfChanged  40 bytes / 10 instructions
 * contract : (Moby *moby, unsigned long long seq, int a, int b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE COMPARE IS 64-BIT AGAINST A ZERO-EXTENDED BYTE
 *
 * `lbu $2,67($4)` then `beq $2,$5`. On the R5900 `beq` compares full 64-bit registers, so the
 * animation id at `moby+0x43` (an unsigned byte) is tested against the *whole* of `$5`. A caller
 * passing anything above 255 -- or with garbage in the upper bits, which the ABI does not forbid
 * for a narrow argument -- never matches, and the blend runs every frame. Ghidra's `ulonglong`
 * for the parameter is reporting exactly this and is worth keeping.
 *
 * ## `$31` IS RESTORED TWICE, ONCE POINTLESSLY
 *
 *     beq $2,$5,0x3e71f0
 *       ld $31,0($29)        <- delay slot: always runs
 *     jal mobyAnimBlendToSequence   <- clobbers $31
 *       nop
 *     ld $31,0($29)          <- restore again
 *
 * The delay-slot restore is dead on the call path. GCC put the epilogue load there because the
 * slot was otherwise empty; the second load then has to undo it. Reproduce both.
 *
 * ## Nothing is marshalled for the call
 *
 * `$4`-`$7` pass straight through: the four parameters of this function are the four parameters
 * of `mobyAnimBlendToSequence` in the same registers, so the `jal`'s delay slot holds a bare
 * `nop`. Pure forwarding.
 */
void effect109dBlendAnimIfChanged_Metropolis(void *moby, unsigned long long seq, int a, int b)
{
    if (*(unsigned char *)((unsigned char *)moby + MOBY_ANIMSEQ) != seq) {
        mobyAnimBlendToSequence_Metropolis(moby, (int)seq, a, b);
    }
}

/* effect109dDetachQueuedChild  188 bytes / 47 instructions
 * contract : (Moby *moby) -> void   (see the return-value note)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE `vaFindPlayerByHandle` CALL IS DEAD, AND THE "RETURN VALUE" IS AN ARTEFACT
 *
 * The first thing the function does is `vaFindPlayerByHandle(pvars[+0x304])`. The result lands in
 * `$2` and is never moved to a callee-saved register, never stored, and never read. If the queued
 * list is non-empty the loop overwrites `$2` immediately.
 *
 * That is why Ghidra types this as `void *` returning `pPVar2`, with a spurious `pPVar2 = 0`
 * inside the loop: on the empty-list path `$2` still holds the player, and on the loop path it
 * holds the final `slt` result, which is zero. Neither is a return value -- **this function is
 * `void`** and no caller may read `$2`. The call itself is either a leftover or is there for a
 * side effect inside `vaFindPlayerByHandle`; nothing in this function uses it.
 *
 * ## DETACHED CHILDREN ARE PUT IN A STATE THE PRUNE PASS DOES NOT COLLECT
 *
 * Every queued child gets `child->state = 1`. `effect109dPruneInactiveQueuedChildren` (batch 113)
 * removes states `0xfd`, `0xfe` and `0x25` -- **1 is not among them**. And this function never
 * touches `pvars->queuedChildCount` and never nulls a slot, so after a detach the queue still
 * holds every child at full length, all of them now detached.
 *
 * Whatever drains the queue is elsewhere. Until that function turns up, treat "detached" and
 * "dequeued" as independent states. Flagged, not resolved.
 *
 * ## The child's own pvars are rewritten, in a fixed order
 *
 *     effect109dOwnerTargetListRemove(child, childPvars[+0x304]);
 *     childPvars[+0x33d] = 1;      (byte)
 *     childPvars[+0x304] = 0;      owner handle cleared
 *     childPvars[+0x29c] = 0;
 *     childPvars[+0x300] = 1;
 *     childPvars[+0x33c] = 0;      (byte)
 *     child->state       = 1;
 *     childPvars[+0x354] = 0;
 *     childPvars[+0x360] = child->position     (128-bit lq/sq)
 *
 * The owner handle is read *before* it is cleared and passed to the removal, so the order of the
 * first three statements is load-bearing.
 *
 * The position copy is a single `lq`/`sq` pair -- a 128-bit load and store, not four words. The
 * `sw $0,+0x354` is scheduled *between* the `lq` and the `sq`, so the quad move is split around
 * an unrelated store; a reconstruction that keeps them adjacent schedules differently.
 *
 * ## Two callee-saved registers hold the same constant
 *
 * `$20` and `$21` are both loaded with 1 at entry and used for `+0x300`/`state` and `+0x33d`
 * respectively. Burning two saved registers on the same immediate is what the source looks like
 * when the two `1`s are different literals rather than one shared local.
 *
 * The child pointer `queued[i]` is re-loaded from memory three times inside one iteration,
 * because `effect109dOwnerTargetListRemove` may write through it.
 */
void effect109dDetachQueuedChild_Metropolis(void *moby)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    void **queued;
    int i;

    vaFindPlayerByHandle_Metropolis(*(int *)(pvars + PV_OWNER_HANDLE));  /* result discarded */

    if (*(int *)(pvars + PV_QUEUED_COUNT) <= 0) {
        return;
    }

    queued = (void **)(pvars + PV_QUEUED);
    i = 0;
    do {
        unsigned char *child = (unsigned char *)*queued;
        unsigned char *cpv = *(unsigned char **)(child + MOBY_PVAR);

        i++;
        effect109dOwnerTargetListRemove_Metropolis(child, *(int *)(cpv + PV_OWNER_HANDLE));
        cpv[PV_FLAG_33D] = 1;
        *(int *)(cpv + PV_OWNER_HANDLE) = 0;
        *(int *)(cpv + PV_FIELD_29C) = 0;
        *(int *)(cpv + PV_DETACH_FLAG) = 1;
        cpv[PV_FLAG_33C] = 0;

        child = (unsigned char *)*queued;
        child[MOBY_STATE] = 1;

        child = (unsigned char *)*queued;
        *(int *)(cpv + PV_FIELD_354) = 0;
        *(Task13QuadWord *)(cpv + PV_DETACH_POSITION) =
            *(const Task13QuadWord *)(child + MOBY_POSITION);

        queued = queued + 1;
    } while (i < *(int *)(pvars + PV_QUEUED_COUNT));
}

/* effect109dQueueDetachChildEvent  212 bytes / 53 instructions
 * contract : (Moby *moby, unsigned long long eventId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x1a11` in the mission def is read as a byte state and compared against 2; what
 *            the states mean is not visible from here
 *
 * ## GHIDRA DROPPED THE FIFTH INTEGER ARGUMENT
 *
 *     addiu $4,$0,1
 *     daddu $5,$18,$0              eventId
 *     lw    $6,24440($2)           [0x1a5f78]
 *     addiu $7,$0,6
 *     jal   family2ObjectBuildPacketHeader
 *       daddu $8,$16,$0            <- the packet pointer, in $8
 *
 * The export shows four arguments. `$8` is the fifth, exactly as the EE ABI's `$4`-`$11` integer
 * sequence predicts. This is the integer counterpart of the `$f12`-only float loss already
 * catalogued (batches 80, 84, 113): **Ghidra stops at `$7`.** Count integer arguments from the
 * `daddu`/`addiu` writes to `$4`-`$11` immediately before the `jal`, never from the export.
 *
 * ## THE MISSION-DEF COUNT IS A DOUBLE INDIRECTION, REACHED THREE WAYS
 *
 * `0x2412a0` holds a *pointer* to the count, so the bound is `**(int **)0x2412a0`. The pointer is
 * fetched absolutely at the loop head, gp-relative (`lw $2,-28320($28)`, $gp = 0x248140) in the
 * `beqz` delay slot, and absolutely again after a match -- three fetches of the same word in one
 * function, two addressing modes. The same split as `effectChildListAdd` (batch 113).
 *
 * Because the pointer is re-fetched every iteration, a callee that swaps the mission-def table
 * changes the loop bound mid-scan.
 *
 * ## The linear search ends on the index, not on the pointer
 *
 * `bnel` annuls its `addiu $16,$16,1` when the ids match, so `$16` stops *on* the match, and the
 * post-loop test is `i == count` -> not found. A found entry leaves `$4` holding the mission def
 * from the last `vaGetMissionDef` call, which is then used for the `+0x1a11` read. So the "did we
 * find it" test and the pointer that gets dereferenced come from two different mechanisms; both
 * must survive.
 *
 * ## Two epilogue entry points
 *
 * `ld $16,0($29)` sits in the delay slot of the `bne` at `0x3e6dbc`, whose target `0x3e6df8`
 * therefore skips the duplicate `ld $16` at `0x3e6df4`. One epilogue, two doors, chosen by which
 * restores have already happened.
 *
 * Note the guard `pvars[+0x304] > 0`: the owner handle is treated as a signed positive id here,
 * while `effect109dDetachQueuedChild` clears it to 0 -- so 0 means "no owner".
 */
void effect109dQueueDetachChildEvent_Metropolis(void *moby, unsigned long long eventId)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    unsigned char *def = 0;
    int i;

    if (*(int *)(pvars + PV_GROUP_TAG) != GROUP_TAG) {
        return;
    }
    if (*(int *)(pvars + PV_OWNER_HANDLE) <= 0) {
        return;
    }

    i = 0;
    while (i < *g_vaMissionDefCount) {
        def = (unsigned char *)vaGetMissionDef_Metropolis(i);
        if (*(int *)def == *(int *)(pvars + PV_OWNER_HANDLE)) {
            break;
        }
        i++;
    }
    if (i == *g_vaMissionDefCount) {
        return;
    }
    if (def[0x1A11] != 2) {
        return;
    }

    {
        void *packet = family2ObjectAllocOutgoingPacket_Metropolis();

        if (packet != 0) {
            *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(
                                 1, eventId, g_family2PacketTag, 6, packet);
        }
    }
}

/* effect109dOwnerTargetListRemove  216 bytes / 54 instructions
 * contract : (Moby *moby, int ownerHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE "REFRESH" IT CALLS ON EVERY PATH DOES NOTHING
 *
 * `effect109dRefreshOwnerTargetLists` (`0x3e30d8`) is called from two sites here -- once right
 * after a successful removal (with the decremented count stored in its `jal` delay slot) and once
 * at the very end when nothing matched. Batch 111 established that that function is **a countdown
 * loop with an empty body**: whatever it was meant to propagate is gone.
 *
 * So the removal is purely local: the entry is spliced out of one owner's list and nothing else
 * in the game is told. Any bookkeeping that used to depend on the refresh is silently absent.
 *
 * ## It returns after the first hit -- no skip bug
 *
 * Unlike `effect109dPruneInactiveQueuedChildren` (batch 113), which advances its index after a
 * removal and skips the entry that slides down, this one `return`s straight after the memmove. A
 * moby appearing twice in one owner's list keeps its second entry, but nothing is skipped.
 *
 * ## The two loop bounds disagree on purpose
 *
 * The scan bound is a **snapshot** -- `$9` holds the count read before the inner loop and `$7` is
 * restored from it at every iteration tail -- while the memmove bound is re-read live from
 * `pvars[+0x00]` on each shift. So the shift sees an updated count and the scan does not. Two
 * readings of the same field in one function; keep them apart.
 *
 * ## The small-pvar layout is now pinned at three offsets
 *
 * `+0x00` list count, `+0x04` owner handle, `+0x10` the `Moby *` array. `+0x00` and `+0x10` agree
 * with `effect109dGroupHasNearbySibling` and `effect109dGroupRandomTen` (batch 113), and `+0x04`
 * is new. This still contradicts `effect109dGroupStartCooldown`'s reading of `+0x00` as a `short`
 * timer with a byte flag at `+0x02` (batch 109). Two layouts, one name; unresolved, nothing
 * renamed.
 *
 * ## Eight owners, scanned unconditionally
 *
 * The outer table is `0x2495c0`, eight `Moby *` slots, and the loop always runs all eight when
 * there is no match. The `addiu $12,$12,1` index bump appears **three** times -- twice in
 * branch-likely delay slots (null slot, owner mismatch) and once at the fall-through -- which is
 * the whole reason Ghidra's version has the increment at the bottom of a `do`/`while` with two
 * early `if`s.
 *
 * `$10` is a duplicate of the list base `$3`, the third instance of the duplicated-pointer idiom
 * in this cluster (`effectChildListAdd`, `effect109dPruneInactiveQueuedChildren`).
 */
void effect109dOwnerTargetListRemove_Metropolis(void *moby, int ownerHandle)
{
    int slot = 0;
    void **owners = g_effect109dOwners;

    do {
        unsigned char *owner = (unsigned char *)*owners;

        if (owner != 0) {
            unsigned char *pvars = *(unsigned char **)(owner + MOBY_PVAR);

            if (*(int *)(pvars + GPV_OWNER_HANDLE) == ownerHandle) {
                int count = *(int *)(pvars + GPV_LIST_COUNT);   /* snapshot */
                void **list = (void **)(pvars + GPV_LIST);
                int i = 0;

                while (i < count) {
                    if (*list == moby) {
                        int j = i + 1;

                        while (j < *(int *)(pvars + GPV_LIST_COUNT)) {
                            ((void **)(pvars + GPV_LIST))[j - 1] =
                                ((void **)(pvars + GPV_LIST))[j];
                            j++;
                        }
                        *(int *)(pvars + GPV_LIST_COUNT) =
                            *(int *)(pvars + GPV_LIST_COUNT) - 1;
                        effect109dRefreshOwnerTargetLists_Metropolis();
                        return;
                    }
                    i++;
                    list = list + 1;
                }
            }
        }
        slot++;
        owners = owners + 1;
    } while (slot < OWNER_TABLE_SLOTS);

    effect109dRefreshOwnerTargetLists_Metropolis();
}

/* effect109dPromoteNextSiblingOnRelease  212 bytes / 53 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `0xff` IS THE "NO DEFERRED-CREATE UID" SENTINEL -- AND ITS SIBLING FUNCTION DOES NOT CHECK IT
 *
 * `beql $4,255,exit` guards the whole body. `effect109dClearSiblingMoby98IfVectorActive`
 * (batch 113) reads the *same* field `pvars[+0x2ac]` and passes it to the *same*
 * `family2ObjectFindDeferredCreateSlotByUid` **without** the guard. Either 0xff is safe to look
 * up, or that function has a latent bad-slot path. Recorded as an asymmetry; I have not chased
 * what `family2ObjectFindDeferredCreateSlotByUid` does with 0xff.
 *
 * ## A NULL TEST THAT CAN NEVER FIRE
 *
 * The loop is only re-entered through `bnez $4` on `entry->object`, so `$4` is non-null at the
 * top of the body -- yet the body opens with `beqz $4, <skip>`. Ghidra prints the redundant
 * `(moby_00 != (Moby *)0x0)` after the loop condition already guaranteed it. Dead code that GCC
 * kept, so the source really did test twice. Emit it.
 *
 * ## The promotion is one store plus one call
 *
 * The first sibling that is neither `moby` itself nor in state `0xfd`/`0xfe` gets
 * `siblingPvars[+0x264] = 0x539` -- the group-leader tag that `effect109dQueueDetachChildEvent`
 * and `effect109dReleaseAndDetach` gate on -- and then
 * `effect109dGroupCollectPathNodes(sibling, 1)`. The tag store lives in the `jal` delay slot, so
 * the new leader is tagged as the collection call is issued.
 *
 * States `0xfd`/`0xfe` are the same "dead or dying" pair that
 * `effect109dPruneInactiveQueuedChildren` tests -- but here they are two separate equality
 * compares against two callee-saved registers (`$18` = 253, `$20` = 254) rather than the
 * `(state + 3) < 2` range trick. **A fourth encoding of the same predicate**, after the three
 * already catalogued.
 *
 * ## Three doors into the index bump
 *
 * `0x3e75f0` (load index), `0x3e75f4` (increment) and `0x3e75f8` (store) are each branched to
 * directly, depending on whether the branch that got there was branch-likely and therefore
 * already ran the load in its delay slot. The index itself lives on the stack at `0($29)` and is
 * reloaded every time -- it is passed by address to
 * `family2ObjectNextDeferredCreateSlotObject`, so it cannot live in a register.
 */
void effect109dPromoteNextSiblingOnRelease_Metropolis(void *moby)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    int uid = *(int *)(pvars + PV_CREATE_UID);
    int slot;
    int index;
    void *entry;
    unsigned char *sibling;

    if (uid == NO_CREATE_UID) {
        return;
    }

    slot = family2ObjectFindDeferredCreateSlotByUid_Metropolis(uid);
    index = 0;

    while ((entry = family2ObjectNextDeferredCreateSlotObject_Metropolis(slot, &index)) != 0) {
        sibling = *(unsigned char **)((unsigned char *)entry + 0x1C);
        if (sibling == 0) {
            return;
        }
        if (sibling != (unsigned char *)moby && sibling != 0 &&
            sibling[MOBY_STATE] != 0xFE && sibling[MOBY_STATE] != 0xFD) {
            unsigned char *spv = *(unsigned char **)(sibling + MOBY_PVAR);

            *(int *)(spv + PV_GROUP_TAG) = GROUP_TAG;
            effect109dGroupCollectPathNodes_Metropolis(sibling, 1);
            return;
        }
        index = index + 1;
    }
}

/* effect109dReleaseAndDetach  248 bytes / 62 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the eight floats are read straight off `$f12`-`$f19`; grouping them as four
 *            (lo, hi) pairs is inference from the `mov.s` duplication pattern, not proof
 *
 * ## THE WORST GHIDRA ARITY FAILURE FOUND SO FAR
 *
 * The export renders the burst call as
 *
 *     effectEmitImpactBurst_Metropolis(0x40400000, 0x40400000, param_1, 0x3f, &DAT_00242ab0, 0xff)
 *
 * -- six arguments, two of which are **float bit patterns printed as integers**. The assembly
 * sets up, before the `jal`:
 *
 *     $f12 = 3.0   $f13 = 6.0   $f14 = 3.0   $f15 = 6.0
 *     $f16 = -1.0  $f17 = -1.0  $f18 = 1.0   $f19 = 1.0
 *     $4 = moby    $5 = 0x3f    $6 = 0x242ab0  $7 = 0xff
 *     $8 = 180     $9 = 0       $10 = 0        $11 = 35
 *     0($29) = 0   8($29) = 3
 *
 * Eighteen arguments: eight floats, eight integers in registers, two spilled to the stack.
 *
 * **This extends the settled EE float ABI.** Batch 84 retracted an earlier over-generalisation
 * after observing `$f12`-`$f17` (six floats) in `vaCreateWidget3c`; this call uses
 * `$f12`-`$f19` -- **eight**. The float argument sequence therefore runs at least that far, and
 * "past the second float they go in integer registers" remains wrong. Update the ABI note.
 *
 * The stack slots are at `0($29)` and `8($29)` with `4($29)` untouched, so the spill area starts
 * at the bottom of the frame here, not at `frameSize($29)`.
 *
 * Each float value is built with `lui` + `mtc1` and then duplicated into the next register with
 * `mov.s` -- 3.0 into `$f12`/`$f14`, 6.0 into `$f13`/`$f15`, -1.0 into `$f16`/`$f17`, 1.0 into
 * `$f18`/`$f19`. Read as four (lo, hi) ranges that is `[3,6]`, `[3,6]`, `[-1,-1]`, `[1,1]` -- two
 * identical spreads and two degenerate ones. Plausible for a particle burst's speed/size/etc.
 * ranges, but the pairing is inferred from the duplication, not read off a callee.
 *
 * ## The branch-likely delay slot is why Ghidra shows the same assignment in both arms
 *
 *     bnel $2,$3,0x3e710c
 *       lw $5,772($17)      <- owner handle, loaded only when NOT a group leader
 *     jal effect109dPromoteNextSiblingOnRelease
 *     lw $5,772($17)        <- and again after the call
 *
 * One load, two copies, because the annulled slot covers the fall-through. The export's
 * `if/else` with an identical `ownerHandle = ...` in both arms is that artefact. Write it as one
 * load after an `if`.
 *
 * ## A call whose entire output is discarded
 *
 * `mobyGetJointWorldPosition(moby, 0, $29+16)` writes a position into a 16-byte stack buffer that
 * nothing ever reads -- the frame's saved registers start at `32($29)`, so `16($29)` is pure
 * scratch. Either the joint lookup has a side effect or this is a leftover, the same shape as the
 * dead `vaFindPlayerByHandle` in `effect109dDetachQueuedChild` above. Two dead calls in one
 * cluster.
 *
 * ## The mode word is a halfword and the mask order is inverted from the export
 *
 *     lhu $2,52($16)  /  ori $2,$2,0x41  /  andi $2,$2,0xefff  /  sh $2,52($16)
 *
 * `moby->modeBits` at `+0x34` is 16 bits. The emitted order is set-then-clear; Ghidra prints
 * `modeBits & 0xefff | 0x41`, which is clear-then-set. They agree only because `0x41 & 0xefff`
 * is `0x41` -- write it the way the assembly does, because a mask that overlapped would not.
 *
 * Bit `0x1000` is cleared and bits `0x40 | 0x01` are set, while `collData` at `+0x98` is nulled
 * -- the same collision-off store that `effect109dClearSiblingMoby98IfVectorActive` (batch 113)
 * makes from an annulled delay slot.
 */
void effect109dReleaseAndDetach_Metropolis(void *moby)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *pvars = *(unsigned char **)(m + MOBY_PVAR);
    float jointPosition[4];
    unsigned short mode;

    if (*(int *)(pvars + PV_GROUP_TAG) == GROUP_TAG) {
        effect109dPromoteNextSiblingOnRelease_Metropolis(moby);
    }
    effect109dOwnerTargetListRemove_Metropolis(moby, *(int *)(pvars + PV_OWNER_HANDLE));

    effectEmitImpactBurst_Metropolis(3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                                     moby, 0x3F, g_effectDefaultAnchor, 0xFF,
                                     180, 0, 0, 35, 0, 3);

    vaSoundPlayByOClassFunc_Metropolis(11, 0, moby, 0x109D);
    mobyGetJointWorldPosition_Metropolis(moby, 0, jointPosition);   /* result discarded */

    mode = *(unsigned short *)(m + MOBY_MODEBITS);
    *(void **)(m + MOBY_COLLDATA) = 0;
    mode = (unsigned short)((mode | 0x0041) & 0xEFFF);
    *(unsigned short *)(m + MOBY_MODEBITS) = mode;

    soundStopHandlesForOwner_Metropolis(moby, 1);
}
