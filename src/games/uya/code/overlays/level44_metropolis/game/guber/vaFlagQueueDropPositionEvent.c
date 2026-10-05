/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: CTF / Siege Flag Drop Position Event
 *
 * Allocates moby event kind 2 with priority 0 and writes drop position (12 bytes).
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int arg, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *src, int size);

void vaFlagQueueDropPositionEvent_Metropolis(unsigned char *moby)
{
    void *event = guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);
    guberEventWriteBytes_Metropolis(event, moby + 0x10, 0x10);
}
