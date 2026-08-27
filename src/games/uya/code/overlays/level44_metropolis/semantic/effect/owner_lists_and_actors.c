/* Owner/target lists, actor colour and popup helpers, sibling fixups
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void matrixTranspose3x3To4x4_Metropolis(void *dst, const void *src);
extern void vecTransformByMatrix3_Metropolis(float *dst, const float *src, const void *m);
extern void uiShowPopupMessage_Metropolis(int id, int a, unsigned int localIndex);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int b);
extern void mobySetPackedColorRgb_Metropolis(void *moby, unsigned int color);
extern void mobyColorPulseQueuePushDefault_Metropolis(void);
extern int family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);
extern int family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *cursor);

extern void *effectChildList_Metropolis[16];
extern void *g_effect109dGroupList[8];   /* 0x2495c0 */
extern int g_viewCameraIndex;            /* 0x241298 */
extern int g_splitScreenLast;            /* 0x242a94 */
extern unsigned char g_actorColorTable[];/* 0x246f10, three bytes per selector */

#define MOBY_STATE     0x0020
#define MOBY_PVAR      0x0068
#define MOBY_COLL_DATA 0x0090
#define MOBY_OCLASS    0x00AA
#define MOBY_PCLASS    0x00B0
#define MOBY_ANIM_SEQ  0x0032
#define MOBY_RMTX      0x00C0

#define P_CAMERA_SLOT  0x24C9

#define PV_OWNER_HANDLE   0x0004
#define PV_TARGET_COUNT   0x000C
#define PV_TARGET_ARRAY   0x0010
#define PV_QUEUED_COUNT   0x0000
#define PV_QUEUED_ORDER   0x0008
#define PV_PAIRED_109E    0x0010

/* effectMotionTransformVectorToMobyLocal  25 instructions
 * contract : (unsigned char *moby, float *out, const float *v, void *matrix) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A NON-NULL MATRIX ARGUMENT SKIPS THE TRANSPOSE ENTIRELY
 *
 * With `matrix == 0` it transposes the moby's 3x3 rotation at `+0xc0` into a 4x4 scratch and
 * transforms through that; otherwise it transforms through the caller's matrix directly and
 * **the moby is not read at all**.
 *
 * So the same function is either "to this moby's local space" or "by this arbitrary matrix",
 * chosen by an argument. Its two wrappers -- `effectMotionGetLocalZComponent` and
 * `effectMotionGetMobyLocalVectorYaw` (batches 109, 110) -- both forward whatever they were
 * given, so the choice belongs to *their* callers.
 *
 * ## The transpose is what makes it "to local"
 *
 * A rotation matrix's transpose is its inverse, so transposing before transforming converts
 * world to local. The 64-byte scratch holds a 4x4 built from a 3x3.
 */
void effectMotionTransformVectorToMobyLocal_Metropolis(unsigned char *moby, float *out,
                                                       const float *v, void *matrix)
{
    unsigned char scratch[64];

    if (matrix == 0) {
        matrixTranspose3x3To4x4_Metropolis(scratch, moby + MOBY_RMTX);
        vecTransformByMatrix3_Metropolis(out, v, scratch);
    } else {
        vecTransformByMatrix3_Metropolis(out, v, matrix);
    }
}

/* effectActorShowTargetingPopup  26 instructions
 * contract : (unsigned char *moby, int usePositiveMessage) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE MESSAGE PAIR IS 0x8c4 / 0x8ca -- SIX APART, NOT ADJACENT
 *
 * `usePositiveMessage` selects between them. Most paired message ids in this project differ by
 * one (`0x1411`/`0x1412` in the flag code); these differ by six, so the intervening five ids
 * belong to something else.
 *
 * ## IT ONLY FIRES FOR THE VIEWED PLAYER, AND ADDRESSES THE POPUP TWO WAYS
 *
 * The owner's camera slot (`+0x24c9`) must equal `g_viewCameraIndex` -- the fifth confirmation
 * that `0x241298` is a camera index, not a count (see the batch-105 correction). Then:
 *
 *     single screen : uiShowPopupMessage(id, 4, 0)
 *     split screen  : uiShowPopupMessage(id, 4, playerIndex)
 *
 * so the local index is passed as literal zero when there is one viewport, even though the
 * value is already in hand.
 *
 * ## It always returns 0
 *
 * The return is a constant; no caller can distinguish "shown" from "suppressed".
 */
int effectActorShowTargetingPopup_Metropolis(unsigned char *moby, int usePositiveMessage)
{
    unsigned char *owner;
    unsigned int playerIndex;
    int messageId = 0x8CA;

    if (usePositiveMessage != 0) {
        messageId = 0x8C4;
    }

    owner = *(unsigned char **)(moby + MOBY_COLL_DATA);
    if (owner != 0) {
        playerIndex = owner[P_CAMERA_SLOT];
        if (playerIndex == (unsigned int)g_viewCameraIndex) {
            if (g_splitScreenLast == 0) {
                uiShowPopupMessage_Metropolis(messageId, 4, 0);
            } else {
                uiShowPopupMessage_Metropolis(messageId, 4, playerIndex);
            }
        }
    }
    return 0;
}

/* effect109dOwnerTargetListAdd  26 instructions
 * contract : (void *moby, int ownerHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE SCAN'S CONDITION IS THE *CONTINUE* CONDITION, NOT THE MATCH
 *
 *     while (slot == 0 || pvars->ownerHandle != ownerHandle) { ... }
 *
 * A `while` whose body only advances, so the loop exits *on* the match. A null slot is skipped
 * rather than terminating -- consistent with `effect109dStartCooldownForOwnerHandle` (batch
 * 110) and inconsistent with the child list, where the first null proves there is space.
 *
 * ## THE CAPACITY TEST IS `> 7` BUT THE ARRAY STARTS AT `+0x10`
 *
 * `if (count > 7) return;` then `(&field_0x10)[count * 4] = moby`. Eight entries from `+0x10`
 * to `+0x2c`. The count field Ghidra names `healthPtrOrOwnerListCount` is doing double duty in
 * its struct guess -- here it is unambiguously a list count.
 */
void effect109dOwnerTargetListAdd_Metropolis(void *moby, int ownerHandle)
{
    unsigned char *pvars = 0;
    int i = 0;

    for (;;) {
        unsigned char *group = (unsigned char *)g_effect109dGroupList[i];

        if (group != 0) {
            pvars = *(unsigned char **)(group + MOBY_PVAR);
            if (*(int *)(pvars + PV_OWNER_HANDLE) == ownerHandle) {
                break;
            }
        }
        i++;
        if (i > 7) {
            return;
        }
    }

    if (*(int *)(pvars + PV_TARGET_COUNT) > 7) {
        return;
    }
    *(void **)(pvars + PV_TARGET_ARRAY
               + *(int *)(pvars + PV_TARGET_COUNT) * 4) = moby;
    *(int *)(pvars + PV_TARGET_COUNT) = *(int *)(pvars + PV_TARGET_COUNT) + 1;
}

/* effect109dRefreshOwnerTargetLists  27 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE INNER LOOP HAS NO BODY
 *
 *     if (group != 0 && pvars != 0 && (n = pvars[0]) > 0) {
 *         do { n--; } while (n != 0);
 *     }
 *
 * A countdown to zero that does nothing. Whatever this function was meant to refresh, the work
 * is gone and only the loop shape remains.
 *
 * ## AND THE COUNTER IT DECREMENTS IS THE OUTER LOOP'S BYTE OFFSET
 *
 * `iVar2` is both the inner countdown and the `i * 4` offset into the group list. The inner
 * loop leaves it at zero, and the outer loop recomputes it (`iVar2 = iVar3 * 4`) at the
 * bottom -- which is the only reason the outer scan still works.
 *
 * That register reuse is presumably what survived when the body was removed. It must be
 * reproduced; a reconstruction with two separate variables would emit different code.
 */
void effect109dRefreshOwnerTargetLists_Metropolis(void)
{
    unsigned char *group;
    unsigned char *pvars;
    int n;
    int i = 0;
    int offset = 0;

    do {
        i++;
        group = *(unsigned char **)((unsigned char *)g_effect109dGroupList + offset);
        if (group != 0) {
            pvars = *(unsigned char **)(group + MOBY_PVAR);
            if (pvars != 0) {
                n = *(int *)pvars;
                if (n > 0) {
                    do {
                        n--;          /* empty body -- see the note */
                    } while (n != 0);
                }
            }
        }
        offset = i * 4;
    } while (i < 8);
}

/* effect109fSyncPairAnimation  28 instructions
 * contract : (unsigned char *moby, int sequence, int blendMode, int blendTicks) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drives a moby and its paired 109e partner to the same animation, each guarded by its own
 * "already there" check.
 *
 * ## THE PARTNER POINTER IS NOT NULL-CHECKED
 *
 * `pvars->paired109eMoby->animSeqId` is dereferenced unconditionally. Every 109f is evidently
 * assumed to have its pair; nothing here defends against a half-constructed one.
 *
 * ## The comparison is unsigned against a signed field
 *
 * `(uint)moby->animSeqId != sequence` -- so a negative sequence id would never match and the
 * blend would fire every frame.
 */
void effect109fSyncPairAnimation_Metropolis(unsigned char *moby, int sequence,
                                            int blendMode, int blendTicks)
{
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *partner = *(unsigned char **)(pvars + PV_PAIRED_109E);

    if ((unsigned int)*(short *)(moby + MOBY_ANIM_SEQ) != (unsigned int)sequence) {
        mobyAnimBlendToSequence_Metropolis(moby, sequence, blendMode, blendTicks);
    }
    if ((unsigned int)*(short *)(partner + MOBY_ANIM_SEQ) != (unsigned int)sequence) {
        mobyAnimBlendToSequence_Metropolis(partner, sequence, blendMode, blendTicks);
    }
}

/* effect109dRenumberQueuedChildSlots  29 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Assigns 1-based ordinals to the queued children that are still eligible.
 *
 * ## FOUR SKIP CONDITIONS, THREE OF WHICH SHARE ONE TAIL
 *
 *     (state + 3) < 2      -- unsigned, so states 0xfd and 0xfe
 *     state == 0x25
 *     child->pVar == this pvar   -- the group itself appearing in its own list
 *
 * Each `else if` re-reads `pvars->queuedChildCount` into the loop bound before continuing --
 * four separate loads of the same field, one per arm, because the arms merge only at the
 * increment.
 *
 * ## THE `(state + 3) < 2` TEST IS THE DELETED/INACTIVE PAIR AGAIN
 *
 * `0xfd` and `0xfe` -- the same two states `weaponPickupDeleteOrDeactivateMoby` checks with
 * two equality tests and `weaponPickupCreateLinkedOClass1af3Visual` checks with a sign test.
 * A third spelling of one condition.
 *
 * ## The counter starts at 1 and the group's own order is zeroed first
 *
 * `pvars->queuedChildOrder = 0` before the loop, so the parent is order 0 and children are
 * 1..n. A child that is skipped keeps whatever order it had.
 */
void effect109dRenumberQueuedChildSlots_Metropolis(unsigned char *moby)
{
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char **children;
    unsigned char *child;
    unsigned char *childPvars;
    int order = 1;
    int i = 0;
    int count;

    *(int *)(pvars + PV_QUEUED_ORDER) = 0;
    count = *(int *)(pvars + PV_QUEUED_COUNT);
    if (count <= 0) {
        return;
    }
    children = (unsigned char **)(pvars + PV_QUEUED_COUNT + 4);

    do {
        child = children[i];
        if ((unsigned char)(child[MOBY_STATE] + 3) >= 2
            && child[MOBY_STATE] != 0x25) {
            childPvars = *(unsigned char **)(child + MOBY_PVAR);
            if (childPvars != pvars) {
                *(int *)(childPvars + PV_QUEUED_ORDER) = order;
                order++;
            }
        }
        i++;
        count = *(int *)(pvars + PV_QUEUED_COUNT);
    } while (i < count);
}

/* effect1a91FindInvalidLinked1a1bSlot  29 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT RETURNS THE FIRST *INVALID* SLOT, AND -1 WHEN EVERYTHING IS VALID
 *
 * Inverted from a normal find: the loop body is one large `||` chain of failure conditions and
 * returns the index as soon as any holds. Falling off the end means every slot passed, which
 * yields `-1`.
 *
 * So `-1` is "no free slot", not "not found".
 *
 * ## FOUR CHAINED VALIDITY TESTS, EACH FEEDING THE NEXT
 *
 *     link = slot[6];                       link != 0
 *     link->+0x31 != 0                      (drawn flag)
 *     back = link->+0x1c;                   back != 0
 *     back->oClass == 0x1a1b && back == slot[0]
 *
 * The last conjunct requires the linked object to point *back* at this slot -- a two-way
 * consistency check, not just a type test.
 *
 * ## The stride is one word but the fields are six words apart
 *
 * `piVar3[6]` read, then `piVar3++`. So consecutive slots overlap in what they read, which is
 * only coherent if the array really is one word per slot with a parallel array six words away.
 */
int effect1a91FindInvalidLinked1a1bSlot_Metropolis(unsigned char *moby)
{
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int count = *(int *)(pvars + 0x468);
    int *slot = (int *)(pvars + 0x310);
    unsigned char *link;
    unsigned char *back;
    int i = 0;

    if (count <= 0) {
        return -1;
    }
    do {
        link = (unsigned char *)slot[6];
        if (link == 0
            || link[0x31] == 0
            || (back = *(unsigned char **)(link + 0x1C)) == 0
            || *(short *)(back + MOBY_OCLASS) != 0x1A1B
            || back != (unsigned char *)slot[0]) {
            return i;
        }
        i++;
        slot++;
    } while (i < count);
    return -1;
}

/* effect109dRestoreSiblingMoby98FromClass  32 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the deferred-create slot that shares this moby's uid and restores every *other*
 * object's collision data from its class.
 *
 * ## THE CURSOR IS A STACK INT PASSED BY ADDRESS AND INCREMENTED BY THE CALLER
 *
 * `family2ObjectNextDeferredCreateSlotObject(slot, &cursor)` reads the cursor, and this
 * function advances it -- so the iterator's state is split between the two. Forgetting the
 * increment would loop forever.
 *
 * ## `moby != pMVar1` skips itself but the loop still advances
 *
 * The self-check guards only the assignment, not the iteration, so the moby's own slot is
 * visited and stepped past.
 */
void effect109dRestoreSiblingMoby98FromClass_Metropolis(unsigned char *moby)
{
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *sibling;
    int slot;
    int entry;
    int cursor = 0;

    slot = family2ObjectFindDeferredCreateSlotByUid_Metropolis(
        *(int *)(pvars + 0x2AC));

    for (;;) {
        entry = family2ObjectNextDeferredCreateSlotObject_Metropolis(slot, &cursor);
        if (entry == 0) {
            return;
        }
        sibling = *(unsigned char **)(entry + 0x1C);
        if (sibling == 0) {
            return;
        }
        if (sibling != moby) {
            *(void **)(sibling + MOBY_COLL_DATA) =
                *(void **)(*(unsigned char **)(sibling + MOBY_PCLASS) + 0x10);
        }
        cursor++;
    }
}

/* effectActorSetColorFromSelector  35 instructions
 * contract : (unsigned char *moby, int selector) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE THREE COLOUR BYTES ARE LOADED OUT OF ORDER: 0, 2, 1
 *
 * `r = tbl[0]; b = tbl[2]; g = tbl[1];` then packed as `b << 16 | 0xff000000 | g << 8 | r`.
 * The scheduling reads the middle byte last; the packing is a normal little-endian RGB with a
 * forced opaque alpha.
 *
 * ## A NEGATIVE SELECTOR YIELDS BLACK, NOT A SKIP
 *
 * The three components are initialised to zero and only overwritten when `selector >= 0`, so
 * `-1` sets the moby to `0xff000000`. There is no early return.
 *
 * ## THE WRITE IS SUPPRESSED BY A PVAR HALFWORD
 *
 * `if (pvar[0x160] == 0)` guards the whole store -- so the colour is computed unconditionally
 * and then thrown away when that field is set.
 */
void effectActorSetColorFromSelector_Metropolis(unsigned char *moby, int selector)
{
    unsigned int r = 0;
    unsigned int g = 0;
    unsigned int b = 0;

    if (selector >= 0) {
        unsigned char *entry = &g_actorColorTable[selector * 3];

        r = entry[0];
        b = entry[2];
        g = entry[1];
    }
    if (*(short *)(*(unsigned char **)(moby + MOBY_PVAR) + 0x160) == 0) {
        mobySetPackedColorRgb_Metropolis(moby,
                                         (b << 16) | 0xFF000000 | (g << 8) | r);
    }
}

/* effectPulseChildrenForParent  36 instructions
 * contract : (unsigned char *parentMoby) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `mobyColorPulseQueuePushDefault` takes its arguments in registers the export
 *            cannot attribute; the `por` before it zeroes a quad for one of them
 *
 * ## IT PULSES THE *FIRST* MATCHING CHILD AND RETURNS
 *
 * The `return` is inside the match, so despite scanning all sixteen slots only one child is
 * ever pulsed per call. A parent with several children in the list gets one of them --
 * whichever occupies the lowest slot.
 *
 * ## The parent is matched through two indirections
 *
 * `child->pVar->+0x70 == parentMoby` -- the child stores its parent in its pvar, not in the
 * moby's own `pParent` field.
 *
 * ## `por $2, $0, $0` again
 *
 * The MMI zero-a-quad idiom, here to build a default colour argument. Third instance after
 * `weaponRewardBuildFacingVector` and `weaponPickupTryGrantOrConsumeForPlayer`.
 */
void effectPulseChildrenForParent_Metropolis(unsigned char *parentMoby)
{
    unsigned char *child;
    int i = 0;

    if (parentMoby == 0) {
        return;
    }
    do {
        i++;
        child = (unsigned char *)effectChildList_Metropolis[i - 1];
        if (child != 0
            && *(unsigned char **)(*(unsigned char **)(child + MOBY_PVAR) + 0x70)
                   == parentMoby) {
            mobyColorPulseQueuePushDefault_Metropolis();
            return;
        }
    } while (i < 16);
}
