/* shelf-compile-profile: opt_stack */

/* Guber Networking: Siege/CTF Flag Pickup Event Serialization
 *
 * vaFlagQueuePickupEvent_Metropolis:
 *   Allocates a Guber moby event (type 0, argument 0, priority 250 / 0xFA)
 *   for a flag moby, serializing the picking player's handle (4 bytes) into
 *   the event stream for network synchronization.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int argument, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *source, int size);

void vaFlagQueuePickupEvent_Metropolis(void *moby, int playerHandle);

void vaFlagQueuePickupEvent_Metropolis(void *moby, int playerHandle)
{
    int value;
    void *event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    value = playerHandle;
    guberEventWriteBytes_Metropolis(event, &value, 4);
}
