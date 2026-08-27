/* Family-two object record creation and moby reuse (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_family2ObjectTable_Metropolis[];                    /* 0x337360 */
extern unsigned char g_family2ObjectClassCallbackTable_Metropolis[];       /* 0x3380b0 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;                         /* 0x2485dc */
extern int g_family2CurrentTick_Metropolis;                                /* 0x1a5f78 */
extern unsigned char guberHeroCallbackTable_Metropolis[];                  /* 0x2463d0 */
extern int family2ObjectFindFreeSlot_Metropolis(void);                     /* 0x531170 */
extern int family2ObjectFindClassCallbackIndex_Metropolis(int oClass);     /* 0x5311a8 */
extern int family2ObjectReleaseForMoby_Metropolis(void *moby);             /* 0x5311e0 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);       /* 0x46a400 */
extern void family2ObjectNoopMaintenance_Metropolis(void);                 /* 0x531168 */

#define FAMILY2_OBJECT_STRIDE          0x44
#define FAMILY2_OBJECT_UID             0x00
#define FAMILY2_OBJECT_GUBER_CALLBACKS 0x14
#define FAMILY2_OBJECT_MOBY            0x1C
#define FAMILY2_OBJECT_CREATED_TICK    0x20
#define FAMILY2_OBJECT_UPDATE          0x28
#define FAMILY2_OBJECT_LOCAL_UPDATE    0x2C
#define FAMILY2_OBJECT_LOCAL_LATCH     0x30
#define FAMILY2_OBJECT_ACTIVE          0x31
#define FAMILY2_OBJECT_PACKET_HEAD     0x38
#define FAMILY2_OBJECT_OWNER           0x3C
#define FAMILY2_OBJECT_OWNER_TICK      0x40

#define CALLBACK_STRIDE                0x10
#define CALLBACK_UPDATE                0x04
#define CALLBACK_LOCAL_UPDATE          0x08

#define MOBY_STATE                     0x20
#define MOBY_GUBER                     0x90
#define MOBY_STRIDE                    0x100

/* family2ObjectCreateOrReuseMoby  364 bytes / 91 instructions
 * contract : (oClass,uid,owner,latch,reuseIndex) -> attached moby, or null
 * confidence: high -- hidden fifth lane, both acquisition paths, record fields/callbacks, attachment, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : reuse index is unchecked and most reused moby/record fields retain old state
 *
 * ## REUSE RELEASES THE OLD RECORD BUT RESETS ONLY THE MOBY STATE BYTE
 *
 * The fifth integer argument arrives in `$t0`; minus one allocates a new moby with 0x400 pvar bytes.
 * Every other value is multiplied by 0x100 without a range check, its moby is released, and only
 * state byte +0x20 is cleared before the same moby is attached to the new record. Record setup writes
 * the fields below but does not clear the remaining 0x44-byte slot, so unrelated fields can remain
 * stale. A missing free slot/class callback or failed new allocation returns null.
 */
void *family2ObjectCreateOrReuseMoby_Metropolis(
    int oClass, int uid, int owner, int localLatch, int reuseMobyIndex)
{
    int slotIndex = family2ObjectFindFreeSlot_Metropolis();
    int callbackIndex;
    unsigned char *moby;
    unsigned char *record;
    unsigned char *callbacks;

    if (slotIndex < 0)
        return 0;
    callbackIndex = family2ObjectFindClassCallbackIndex_Metropolis(oClass);
    if (callbackIndex < 0)
        return 0;

    if (reuseMobyIndex == -1) {
        moby = (unsigned char *)vaMobyCreateFunc_Metropolis(oClass, 0x400);
        if (moby == 0)
            return 0;
    } else {
        moby = vaBEGIN_MOBY_PTR_Metropolis + reuseMobyIndex * MOBY_STRIDE;
        (void)family2ObjectReleaseForMoby_Metropolis(moby);
        moby = vaBEGIN_MOBY_PTR_Metropolis + reuseMobyIndex * MOBY_STRIDE;
        moby[MOBY_STATE] = 0;
    }

    record = g_family2ObjectTable_Metropolis + slotIndex * FAMILY2_OBJECT_STRIDE;
    callbacks = g_family2ObjectClassCallbackTable_Metropolis +
                callbackIndex * CALLBACK_STRIDE;
    *(void **)(record + FAMILY2_OBJECT_GUBER_CALLBACKS) =
        guberHeroCallbackTable_Metropolis;
    record[FAMILY2_OBJECT_LOCAL_LATCH] = (unsigned char)localLatch;
    *(unsigned char **)(record + FAMILY2_OBJECT_MOBY) = moby;
    record[FAMILY2_OBJECT_ACTIVE] = 1;
    *(int *)(record + FAMILY2_OBJECT_CREATED_TICK) = g_family2CurrentTick_Metropolis;
    *(int *)(record + FAMILY2_OBJECT_UID) = uid;
    *(void **)(record + FAMILY2_OBJECT_UPDATE) =
        *(void **)(callbacks + CALLBACK_UPDATE);
    *(void **)(record + FAMILY2_OBJECT_LOCAL_UPDATE) =
        *(void **)(callbacks + CALLBACK_LOCAL_UPDATE);
    *(int *)(record + FAMILY2_OBJECT_OWNER) = owner;
    *(int *)(record + FAMILY2_OBJECT_OWNER_TICK) = g_family2CurrentTick_Metropolis;
    *(void **)(record + FAMILY2_OBJECT_PACKET_HEAD) = 0;
    *(unsigned char **)(moby + MOBY_GUBER) = record;
    family2ObjectNoopMaintenance_Metropolis();
    return moby;
}
