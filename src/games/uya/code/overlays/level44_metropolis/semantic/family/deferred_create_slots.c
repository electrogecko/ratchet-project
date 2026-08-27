/* Family-two deferred-create slot lookup and iteration (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_family2DeferredCreateSlots_Metropolis[];             /* 0x338150 */
extern void *family2ObjectFindByUid_Metropolis(int uid);                     /* 0x530f20 */

#define DEFERRED_SLOT_COUNT       40
#define DEFERRED_SLOT_STRIDE      0x30
#define DEFERRED_SLOT_UID         0x00
#define DEFERRED_SLOT_OBJECT_COUNT 0x04
#define DEFERRED_SLOT_OBJECT_UIDS 0x08

/* family2ObjectFindDeferredCreateSlotByUid  56 bytes / 14 instructions
 * contract : (uid) -> first matching deferred slot index, else minus one
 * confidence: high -- table base, 0x30 stride, 40-entry bound, first-match return, and miss are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : uid zero is not treated specially and can match an unused-looking slot
 */
int family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid)
{
    int i;
    for (i = 0; i < DEFERRED_SLOT_COUNT; ++i) {
        if (*(int *)(g_family2DeferredCreateSlots_Metropolis +
                    i * DEFERRED_SLOT_STRIDE + DEFERRED_SLOT_UID) == uid)
            return i;
    }
    return -1;
}

/* family2ObjectNextDeferredCreateSlotObject  172 bytes / 43 instructions
 * contract : (slotIndex,cursor) -> first resolvable object at or after cursor, else null
 * confidence: high -- slot addressing, count gate, UID lookup, cursor mutation, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : slot index and stored count are unchecked; corrupt values read outside the 0x30-byte record
 *
 * ## A SUCCESSFUL LOOKUP DOES NOT ADVANCE THE CALLER'S CURSOR
 *
 * Retail advances `*cursor` only after an unresolved UID. When lookup succeeds it returns the
 * object immediately with the cursor still pointing at that UID. Callers that want the following
 * object must increment the cursor themselves. Missing objects are skipped persistently.
 */
void *family2ObjectNextDeferredCreateSlotObject_Metropolis(
    int slotIndex, int *cursor)
{
    unsigned char *slot =
        g_family2DeferredCreateSlots_Metropolis + slotIndex * DEFERRED_SLOT_STRIDE;

    while (*cursor < *(int *)(slot + DEFERRED_SLOT_OBJECT_COUNT)) {
        int uid = *(int *)(slot + DEFERRED_SLOT_OBJECT_UIDS + *cursor * 4);
        void *object = family2ObjectFindByUid_Metropolis(uid);
        if (object != 0)
            return object;
        *cursor = *cursor + 1;
    }
    return 0;
}
