/* shelf-compile-profile: opt_stack */

/* Guber Networking: Siege/CTF Flag Return Event Serialization
 *
 * vaFlagQueueReturnEvent_Metropolis:
 *   Allocates a Guber moby event (type 1, argument 0, priority 0)
 *   for a flag moby to signal flag return/reset to base, writing two
 *   sequential 1-byte payload fields: the return reason code followed
 *   by the flag's assigned team ID.
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int argument, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *source, int size);

void vaFlagQueueReturnEvent_Metropolis(void *moby, int reason, unsigned char team);

void vaFlagQueueReturnEvent_Metropolis(void *moby, int reason, unsigned char team)
{
    char val;
    void *event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0);
    val = reason;
    guberEventWriteBytes_Metropolis(event, &val, 1);
    val = team;
    guberEventWriteBytes_Metropolis(event, &val, 1);
}
