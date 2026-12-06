/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Node / Turret Clear Target Event
 *
 * Queues a type-1 target event and removes active type-2 events.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int type, int arg2, int priority);
void *guberEventFindQueuedForMoby_Metropolis(void *moby, int type, int mode);
void guberEventRemoveQueued_Metropolis(void *event);

void nodeOrTurretQueueClearTargetEvent_Metropolis(Moby *moby)
{
    unsigned char *event;

    guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    event = (unsigned char *)guberEventFindQueuedForMoby_Metropolis(moby, 2, 0);
    if (event != 0 && event[0x55] != 0)
        guberEventRemoveQueued_Metropolis(event);
}
