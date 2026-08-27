/* Guber object release and moby lifecycle (Task 13, semantic reconstruction -- not linked). */
#include "proposed/guber.h"

extern GuberObject *g_guberFamilyActiveHead[];   /* 0x2494c0 */
extern GuberObject *g_guberFamilyFreeHead[];     /* 0x2494e0 */
extern int g_localOwnerId;                       /* 0x249a74 */

/* Base-executable global, reached lui/lw rather than %gp_rel so the address is
 * unambiguous.
 *
 * RESOLVED since this file was written. playerClearVehicleChildPendingState
 * compares this global against a wrapped player SLOT index, so it holds an index
 * in player-slot space -- not an opaque handle. It follows that
 * GuberMobyObject.masterHandle, compared against it below, is a slot index too,
 * which agrees with masterPeer being independently shown to be one in
 * guberMobyChooseNextMaster.
 *
 * Kept under its address-based name until something establishes WHICH slot it
 * holds (local player, host, or current master). */
extern int g_playerSlot_1A5E58;   /* 0x1a5e58 */

extern void vaDeleteMaster_Metropolis(GuberObject *o);
extern void **vaGetMobyFunctions_Metropolis(void *moby);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int flags);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void mobySpawnInitFromSource_Metropolis(void *moby, void *source);
extern void guberMobyAttachToMoby_Metropolis(GuberMobyObject *o, void *moby);
extern GuberMobyObject *guberObjectCreateFromUID_Metropolis(unsigned int uid, int owner);
extern void guberMobyQueueMasterGrant_Metropolis(GuberMobyObject *o, int target,
                                                 unsigned char a, unsigned char b);

/* guberObjectRelease  58 instructions
 * contract : (GuberObject *o) -> GuberObject *, the object that followed it on the
 *            active list
 * confidence: high -- every branch-likely accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The exact inverse of guberObjectCreateFromUID: unlink from the family's active
 * list, splice onto its free list, mark state 2.
 *
 * Two details worth keeping:
 *
 * It returns `o->next` **captured at entry**, before any unlinking. That is what
 * lets a caller release objects while walking the active list, and it is the same
 * problem guberObjectDispatchActiveCallbacks solves with its delay slot -- read
 * the link before destroying the node. Two different functions, two different
 * mechanisms, same hazard.
 *
 * A master is deleted only when there is a local id AND the object is owned by it,
 * the same guard guberObjectCreateFromUID uses to decide whether to create one.
 * Create and release are symmetric about that condition, not just about the lists.
 *
 * state is set to 2 rather than 0. Both count as recyclable to
 * guberObjectPackUid, so the choice of 2 is carrying information this
 * reconstruction cannot see -- "released" as distinct from "never used".
 */
GuberObject *guberObjectRelease_Metropolis(GuberObject *o)
{
    int family = (int)(((unsigned char *)o)[3] & 0xF);
    GuberObject *nextActive = o->next;   /* captured before anything is unlinked */
    GuberObject *freeHead;

    o->state = 2;

    if (g_localOwnerId != -1 && o->owner == g_localOwnerId) {
        vaDeleteMaster_Metropolis(o);
    }

    if (o->prev != 0) {
        o->prev->next = o->next;
    }
    if (o->next != 0) {
        o->next->prev = o->prev;
    }
    if (g_guberFamilyActiveHead[family] == o) {
        g_guberFamilyActiveHead[family] = o->next;
    }
    o->prev = 0;

    freeHead = g_guberFamilyFreeHead[family];
    o->next = freeHead;
    if (freeHead != 0) {
        freeHead->prev = o;
    }
    g_guberFamilyFreeHead[family] = o;

    return nextActive;
}

/* guberMobyApplyMasterTransfer  31 instructions
 * contract : (GuberMobyObject *o, int target, unsigned char a,
 *             unsigned char b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the comparison against g_playerSlot_1A5E58 is
 *            now readable: the global holds a player slot index, so this compares
 *            the object's master slot against it. See the note above.
 *
 * Hands mastery to another peer: drop the local master if this object is the one
 * the sentinel names, announce the grant, then clear both the owner and the
 * handle to -1.
 *
 * Ordering matters and is preserved: the grant is queued *before* owner is
 * cleared, so guberMobyQueueMasterGrant still sees the old owner. Clearing first
 * would change what goes on the wire.
 */
void guberMobyApplyMasterTransfer_Metropolis(GuberMobyObject *o, int target,
                                             unsigned char a, unsigned char b)
{
    if (o->masterHandle == g_playerSlot_1A5E58) {
        vaDeleteMaster_Metropolis(&o->base);
    }

    guberMobyQueueMasterGrant_Metropolis(o, target, a, b);

    o->base.owner = -1;
    o->masterHandle = -1;
}

/* guberMobyDeleteAndMobyDelete  35 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Tears down the guber object bound to a moby, then deletes the moby itself.
 *
 * The guber object is found by calling the moby's own function table slot +0x04 --
 * the same slot guberMobyEnsureStatic calls on the dynamic path. So slot +0x04 is
 * "give me your guber object", and EnsureStatic was not calling an initialiser
 * after all. Worth correcting anyone's mental model, including this file's.
 *
 * The reset block is the single densest source of GuberMobyObject fields in the
 * cluster: +0x38 through +0x4c go to -1, +0x2c and +0x30 and +0x50 to 0, +0x51 to
 * 1. Written in retail's order, which is not sorted by offset -- preserved rather
 * than tidied so the correspondence to the assembly stays checkable.
 *
 * Note moby is cleared *before* guberObjectRelease runs, so release cannot follow
 * the pointer back. Deliberate ordering, not incidental.
 */
void guberMobyDeleteAndMobyDelete_Metropolis(void *moby)
{
    void **funcs = vaGetMobyFunctions_Metropolis(moby);
    GuberMobyObject *(*getObject)(void *) =
        (GuberMobyObject *(*)(void *))funcs[0x04 / 4];
    GuberMobyObject *o = getObject(moby);

    if (o != 0) {
        o->moby = 0;
        guberObjectRelease_Metropolis(&o->base);

        o->unk_4c = -1;
        o->flag51 = 1;
        o->controlFlag = 0;
        o->masterDeadlineFrame = 0;
        o->masterHandle = -1;
        o->masterPeer = -1;
        o->unk_38 = -1;
        o->unk_44 = -1;
        o->unk_3c = -1;
        o->unk_40 = -1;
        o->flag50 = 0;
    }

    vaMobyDeleteFunc_Metropolis(moby);
}

/* guberMobyCreateDynamicFromUID  39 instructions
 * contract : (int oClass, unsigned int uid, void *source,
 *             unsigned char controlFlag) -> GuberMobyObject *, null if the
 *            family's free list is empty
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The full creation path for a networked moby: reserve the guber object for the
 * UID, create the moby, spawn it from a source template, cache two things off the
 * moby, bind the two together, and record the control flag.
 *
 * The owner passed to guberObjectCreateFromUID is -1. Recall that
 * guberObjectReserveNextUid *replaces* a -1 with the local id while
 * guberObjectCreateFromUID stores it verbatim -- so an object created here is
 * genuinely unowned until an event assigns it. The two-sided -1 recorded earlier
 * in this cluster is load-bearing exactly here.
 *
 * 0x80 is passed as vaMobyCreateFunc's second argument. Recorded, not explained.
 */
GuberMobyObject *guberMobyCreateDynamicFromUID_Metropolis(int oClass,
                                                          unsigned int uid,
                                                          void *source,
                                                          unsigned char controlFlag)
{
    GuberMobyObject *o = guberObjectCreateFromUID_Metropolis(uid, -1);
    void *moby;
    void **funcs;

    if (o == 0) {
        return 0;
    }

    moby = vaMobyCreateFunc_Metropolis(oClass, 0x80);
    o->moby = moby;
    mobySpawnInitFromSource_Metropolis(moby, source);

    o->mobyTag = *(unsigned short *)((char *)o->moby + 0x34);

    funcs = vaGetMobyFunctions_Metropolis(o->moby);
    o->mobyFunc = funcs[0x08 / 4];

    guberMobyAttachToMoby_Metropolis(o, o->moby);
    o->controlFlag = controlFlag;

    return o;
}
