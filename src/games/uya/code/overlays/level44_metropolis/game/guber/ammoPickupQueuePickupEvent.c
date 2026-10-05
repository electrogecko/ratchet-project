/* shelf-compile-profile: opt_stack */

/* Guber Networking: Ammo Pickup Event Serialization
 *
 * ammoPickupQueuePickupEvent_Metropolis:
 *   Allocates a Guber moby event (type 0, argument 0, priority 250 / 0xFA)
 *   and writes the collecting player's handle (4 bytes) into the event
 *   payload buffer for network replication across clients.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int argument, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *source, int size);

void ammoPickupQueuePickupEvent_Metropolis(void *moby, int playerHandle);

void ammoPickupQueuePickupEvent_Metropolis(void *moby, int playerHandle)
{
    int value;
    void *event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    value = playerHandle;
    guberEventWriteBytes_Metropolis(event, &value, 4);
}
