/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern void *guberEventFindQueuedForMoby_Metropolis(void *moby, int eventType, void *param);

int weaponPickupHasQueuedPlayerTakeEvent_Metropolis(void *moby) {
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}
