#include "uya_overlay_types.h"

extern void guberEventCreateForMoby_Metropolis(void *guber, int eventType, int unk, int timeout);
extern int guberEventFindQueuedForMoby_Metropolis(void *guber, int eventType, int unk);

void weaponPickupQueueCleanupEvent_Metropolis(void *guber)
{
    register int r_a1 __asm__("$5") = 2;
    __asm__ volatile("" : "+r"(r_a1));
    guberEventCreateForMoby_Metropolis(guber, r_a1, 0, 250);
}

int weaponPickupHasQueuedPlayerTakeEvent_Metropolis(void *guber)
{
    return (unsigned int)guberEventFindQueuedForMoby_Metropolis(guber, 1, 0) != 0;
}
