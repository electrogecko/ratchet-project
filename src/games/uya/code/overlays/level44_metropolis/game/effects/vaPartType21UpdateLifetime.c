/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Effects Subsystem: Particle Type 0x21 Lifetime Updater
 *
 * Ticks particle lifetime counter at offset +10 and deletes particle upon expiration.
 */

int vaFastDecTimeShort_Metropolis(short *time);
void vaDeletePart_Metropolis(void *part);

void vaPartType21UpdateLifetime_Metropolis(unsigned char *part)
{
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)) != 0) {
        vaDeletePart_Metropolis(part);
    }
}
