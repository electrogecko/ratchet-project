/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Gatling Turret Read Pending Damage
 *
 * Consumes queued type-2 payload into damage float and contribution bytes.
 */

void *guberEventFindQueuedForMoby_Metropolis(void *moby, int type, int mode);
void guberEventReadBytes_Metropolis(void *event, void *destination, int size);

float gatlingTurretReadPendingDamageEvent_Metropolis(Moby *moby, void *contributionBytes)
{
    float damage = 0.0f;
    unsigned char *event = (unsigned char *)guberEventFindQueuedForMoby_Metropolis(moby, 2, 1);

    if (event != 0) {
        event[0x54] = 0;
        guberEventReadBytes_Metropolis(event, &damage, 4);
        guberEventReadBytes_Metropolis(event, contributionBytes, 8);
    }
    return damage;
}
