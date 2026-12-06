/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Gatling Turret Destroyed Event
 *
 * Queues eight contribution bytes into type-1 event and removes type-2 event.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int type, int arg2, int priority);
void *guberEventFindQueuedForMoby_Metropolis(void *moby, int type, int mode);
void guberEventWriteBytes_Metropolis(void *event, const void *source, int size);
void guberEventRemoveQueued_Metropolis(void *event);

void gatlingTurretQueueDestroyedEvent_Metropolis(Moby *moby, const void *contributionBytes)
{
    void *created = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    unsigned char *queued;

    guberEventWriteBytes_Metropolis(created, contributionBytes, 8);
    queued = (unsigned char *)guberEventFindQueuedForMoby_Metropolis(moby, 2, 0);
    if (queued != 0 && queued[0x55] != 0)
        guberEventRemoveQueued_Metropolis(queued);
}
