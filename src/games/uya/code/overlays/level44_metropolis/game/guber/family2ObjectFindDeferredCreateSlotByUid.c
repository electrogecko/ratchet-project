/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Family-two Deferred Create Slot Search
 *
 * Scans the 4-entry deferred creation table at g_family2DeferredCreateTable_Metropolis
 * for an active slot matching the specified actor UID.
 */

extern unsigned char g_family2DeferredCreateSlots_Metropolis[];

#define DEFERRED_SLOT_COUNT       40
#define DEFERRED_SLOT_STRIDE      0x30
#define DEFERRED_SLOT_UID         0x00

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
