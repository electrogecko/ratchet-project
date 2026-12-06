/* shelf-compile-profile: opt_stack */

/* Guber Subsystem: Weapon Reward Event Serialization
 *
 * Handles network event creation and payload serialization for weapon reward mobys.
 *
 * weaponRewardQueueClaimEvent_Metropolis:
 *   Allocates a Guber moby event of kind 0 (claim) with priority 250 (0xFA),
 *   and writes the 4-byte claiming player handle into the event stream.
 *
 * weaponRewardQueueMaskEvent_Metropolis:
 *   Allocates a Guber moby event of kind 1 (weapon mask) with priority 250 (0xFA).
 *   Reads the 16-bit weapon mask components at offsets +0x08 and +0x0A from the
 *   moby's auxiliary state structure (moby + 0x68) and writes each 2-byte word
 *   sequentially into the event stream.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int argument, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *source, int size);

void weaponRewardQueueClaimEvent_Metropolis(void *moby, int playerHandle);
void weaponRewardQueueMaskEvent_Metropolis(void *moby);

void weaponRewardQueueClaimEvent_Metropolis(void *moby, int playerHandle)
{
    int val;
    void *event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    val = playerHandle;
    guberEventWriteBytes_Metropolis(event, &val, 4);
}

void weaponRewardQueueMaskEvent_Metropolis(void *moby)
{
    unsigned short val;
    char *pVar;
    void *event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    pVar = *(char **)((char *)moby + 0x68);
    val = *(unsigned short *)(pVar + 8);
    guberEventWriteBytes_Metropolis(event, &val, 2);
    val = *(unsigned short *)(pVar + 0xA);
    guberEventWriteBytes_Metropolis(event, &val, 2);
}
