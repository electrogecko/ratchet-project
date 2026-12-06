/* Guber object allocation and deferred master creation (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include "proposed/guber.h"

extern int guberObjectPackUid_Metropolis(int family, int owner, int index);
extern void vaCreateMaster_Metropolis(void *object, int arg);
extern void guberMasterPoolInitFamily0_Metropolis(int family);
extern void guberMasterPoolInitFamily1_Metropolis(int family);
extern void guberMasterPoolInitFamily2_Metropolis(int family);
extern void guberMasterPoolInitFamily3_Metropolis(int family);
extern void guberMasterPoolInitFamily4_Metropolis(int family);
extern void guberMasterPoolInitFamily5_Metropolis(int family);
extern void guberMasterPoolInitFamily6_Metropolis(int family);
extern void guberMasterPoolInitFamily7_Metropolis(int family);

extern int g_guberFamilyStride[];               /* 0x246080 */
extern GuberObject *g_guberFamilyActiveHead[];  /* 0x2494c0 */
extern GuberObject *g_guberFamilyFreeHead[];    /* 0x2494e0 */
extern unsigned char *g_guberFamilyStorage[];   /* 0x249500 */
extern int g_guberDefaultOwnerId;               /* 0x249a70 */
extern int g_guberLocalOwnerId;                 /* 0x249a74 */

extern unsigned char g_netSession[];            /* 0x1a5e50, base ELF */
#define SESSION_PEER_COUNT 0x12C
#define SESSION_PEER_IDS   0x148

/* GuberObject links, inside the 0x18-byte header:
 *   +0x00 w  packed UID     +0x04 w  owner      +0x08 w  state, 1 = live
 *   +0x0c w  next           +0x10 w  prev       +0x14 w  vtable
 */
#define OBJ_UID    0x00
#define OBJ_OWNER  0x04
#define OBJ_STATE  0x08
#define OBJ_NEXT   0x0C
#define OBJ_PREV   0x10
#define OBJ_VTABLE 0x14

#define VT_INIT_INSTANCE 0x08

#define UID_FAMILY_MASK  0x0F000000
#define UID_FAMILY_SHIFT 24
#define FAMILY_MOBY      7
#define FAMILY_COUNT     8

/* guberIsHostInSessionList  18 instructions
 * contract : (int peerId) -> int, 1 if present
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Linear search of the session's peer id array. Nothing subtle except that the
 * count and the array are 0x20 bytes apart in the session block and the count is
 * loaded once, so a peer list that changes underneath the loop is not re-read --
 * the opposite of what `guberEventSendPending` does with the same block.
 */
int guberIsHostInSessionList_Metropolis(int peerId)
{
    int count = *(int *)(g_netSession + SESSION_PEER_COUNT);
    const int *ids = (const int *)(g_netSession + SESSION_PEER_IDS);
    int i;

    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (ids[i] == peerId) {
            return 1;
        }
    }
    return 0;
}

/* guberMasterPoolsInit  21 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Eight calls, families 0 through 7, each to its own function. Same shape as
 * `guberObjectPoolsInitAll` and its seven -- and now known to be the same reason:
 * per-family constants folded into otherwise identical bodies. Note this one covers
 * family **0**, which the object-pool side skips; the two together span 0..7 exactly
 * once.
 */
void guberMasterPoolsInit_Metropolis(void)
{
    guberMasterPoolInitFamily0_Metropolis(0);
    guberMasterPoolInitFamily1_Metropolis(1);
    guberMasterPoolInitFamily2_Metropolis(2);
    guberMasterPoolInitFamily3_Metropolis(3);
    guberMasterPoolInitFamily4_Metropolis(4);
    guberMasterPoolInitFamily5_Metropolis(5);
    guberMasterPoolInitFamily6_Metropolis(6);
    guberMasterPoolInitFamily7_Metropolis(7);
}

/* guberObjectCreateLocal  69 instructions
 * contract : (int family, int owner, void *ownerRef) -> GuberObject *, or NULL when
 *            the family's free list is empty
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hazard   : the free-list unlink writes `next->prev = 0` **without checking that
 *            `next` is non-NULL**. Allocating the last object of a family therefore
 *            stores a zero word at absolute address 0x10.
 * reach    : evidence it can occur. `guberObjectPoolInitFamily` builds the free list
 *            NULL-terminated -- it writes 0 into the last element's `+0x0c`
 *            explicitly -- so the list is not circular and its final entry always
 *            has a NULL next. Any family whose pool is fully allocated reaches this.
 *            No caller was found that checks availability first;
 *            `guberMobyCreateForStaticMoby` tests the result, which is after the
 *            fact.
 * risks    : none
 *
 * Takes the head of a family's free list, moves it to the head of the active list,
 * stamps it with a packed UID and runs the family's instance initialiser.
 *
 * ## `owner` of -1 means "use the default"
 *
 * Selected with `nor` + `movn` rather than a comparison: `~owner` is non-zero for
 * everything except -1, and `movn` takes the caller's value on non-zero. So the test
 * for -1 is done without materialising -1 at all. The same idiom appears in
 * `guberMobyCreateForStaticMoby`, which does it one level up as well.
 *
 * ## The index is recovered by dividing, not stored
 *
 * `(object - storage[family]) / stride[family]` -- and here it really is a `div`,
 * not the modular-inverse idiom, because the stride comes from a table rather than a
 * constant. Same fact recovered two different ways in the same cluster: whichever of
 * the two you see tells you whether the stride was known at compile time.
 *
 * ## The instance initialiser is the vtable's first non-null slot
 *
 * `object->vtable[+0x08]`, called with the object as its only argument. For family 7
 * that is `guberMobyResetFields`; for family 1 it is a noop. The two null words at
 * the top of every guber vtable are why the first real slot is at +0x08.
 *
 * ## A master is created only for objects the local peer owns
 *
 * After construction, `g_guberLocalOwnerId` is compared to -1 and then to the
 * caller's `ownerRef`. Both must pass. So an object created on behalf of a remote
 * peer gets no master, and neither does anything created before the local id is
 * assigned -- which is the -1 case, and is why the check is against -1 rather than
 * against zero.
 */
GuberObject *guberObjectCreateLocal_Metropolis(int family, int owner,
                                               void *ownerRef)
{
    unsigned char *obj;
    unsigned char *next;
    unsigned char *activeHead;
    int uid = (owner == -1) ? g_guberLocalOwnerId : owner;
    int index;

    obj = (unsigned char *)g_guberFamilyFreeHead[family];
    if (obj == 0) {
        return 0;
    }

    next = *(unsigned char **)(obj + OBJ_NEXT);
    g_guberFamilyFreeHead[family] = (GuberObject *)next;
    *(unsigned char **)(next + OBJ_PREV) = 0;   /* hazard: `next` may be NULL */
    *(unsigned char **)(obj + OBJ_PREV) = 0;

    activeHead = (unsigned char *)g_guberFamilyActiveHead[family];
    *(unsigned char **)(obj + OBJ_NEXT) = activeHead;
    activeHead = (unsigned char *)g_guberFamilyActiveHead[family];
    if (activeHead != 0) {
        *(unsigned char **)(activeHead + OBJ_PREV) = obj;
    }

    index = (int)(obj - g_guberFamilyStorage[family]) / g_guberFamilyStride[family];
    g_guberFamilyActiveHead[family] = (GuberObject *)obj;

    *(int *)(obj + OBJ_UID) = guberObjectPackUid_Metropolis(family, uid, index);
    *(int *)(obj + OBJ_STATE) = 1;
    *(void **)(obj + OBJ_OWNER) = ownerRef;

    {
        unsigned char *vtable = *(unsigned char **)(obj + OBJ_VTABLE);
        void (*init)(void *) =
            *(void (**)(void *))(vtable + VT_INIT_INSTANCE);

        init(obj);
    }

    if (g_guberLocalOwnerId != -1 && ownerRef == (void *)g_guberLocalOwnerId) {
        vaCreateMaster_Metropolis(obj, 1);
    }
    return (GuberObject *)obj;
}

/* guberObjectCreateDeferredMasters  54 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Sweeps all eight families' active lists and creates a master for every ownerless
 * object that does not have one yet. The counterpart to the tail of
 * `guberObjectCreateLocal`: objects created while the local id was still unassigned
 * get picked up here once it is.
 *
 * ## The whole sweep is gated on one equality
 *
 * `g_guberDefaultOwnerId == g_guberLocalOwnerId` and nothing happens otherwise. Both
 * are set to -1 by `guberObjectPoolsInitAll`, so the sweep runs from startup until
 * the two diverge -- which reads as "this peer is the authority" rather than as a
 * staleness check.
 *
 * ## The moby family alone gets a veto
 *
 * Objects whose UID family nibble is **not** 7 always get a master. Family 7 gets
 * one only when its `+0x2c` byte is clear -- the byte
 * `guberMobyCreateForStaticMoby` copies from its third argument.
 *
 * `+0x2c` is **not** "suppress mastering", which is how it reads from here alone.
 * `guberMobyUpdateMasterMigration` gates its entire body on the same byte being
 * **set**: an object with `+0x2c` gets its master through migration instead. So this
 * sweep is not vetoing anything, it is declining to duplicate work. One field, two
 * consumers, opposite polarities -- and the single-consumer reading was wrong in
 * exactly the way this cluster's naming rule warns about.
 *
 * That asymmetry is easy to reverse when reading: the family test branches *into*
 * the middle of the veto check, landing on a `beqz` whose register is already 1 on
 * that path. Following the branch target instead of the register makes it look like
 * non-moby objects are the ones being skipped.
 *
 * ## Both loops are the compiler's, not the source's
 *
 * The family loop counts 0..7 with the bound tested at the bottom, and the list walk
 * pre-loads the next `+0x04` into a branch-likely delay slot. Neither shape survives
 * a naive `for`; both are written here as the ordinary loops they came from.
 */
void guberObjectCreateDeferredMasters_Metropolis(void)
{
    int family;

    if (g_guberDefaultOwnerId != g_guberLocalOwnerId) {
        return;
    }

    for (family = 0; family < FAMILY_COUNT; family++) {
        unsigned char *obj = (unsigned char *)g_guberFamilyActiveHead[family];

        while (obj != 0) {
            if (*(int *)(obj + OBJ_OWNER) == -1) {
                int nibble = (*(int *)(obj + OBJ_UID) & UID_FAMILY_MASK)
                             >> UID_FAMILY_SHIFT;

                if (nibble != FAMILY_MOBY || obj[0x2C] == 0) {
                    vaCreateMaster_Metropolis(obj, 1);
                }
            }
            obj = *(unsigned char **)(obj + OBJ_NEXT);
        }
    }
}
