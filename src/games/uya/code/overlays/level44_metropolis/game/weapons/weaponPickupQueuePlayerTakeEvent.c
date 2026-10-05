/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Weapons Subsystem: Weapon Pickup Player Take Event
 *
 * Allocates moby event kind 0 with priority 250 (0xFA) and writes player UID.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int arg, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *src, int size);

void weaponPickupQueuePlayerTakeEvent_Metropolis(void *moby, int playerUid)
{
    void *event;
    int payload[4];

    event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    payload[0] = playerUid;
    guberEventWriteBytes_Metropolis(event, payload, 4);
}
