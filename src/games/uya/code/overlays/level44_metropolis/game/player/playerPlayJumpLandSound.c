/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Player Subsystem: Jump Land Sound Trigger
 *
 * Plays indexed anim-variant sound and queues delayed hero sound 28.
 */

#define P_SOUND_VARIANT 0x37B

void playerPlayIndexedAnimVariantSound_Metropolis(void *p, int variant, int a, int b, int c);
void playerQueueDelayedHeroSound_Metropolis(void *p, int sound, int delay, int extra);

void playerPlayJumpLandSound_Metropolis(unsigned char *p)
{
    playerPlayIndexedAnimVariantSound_Metropolis(p, p[P_SOUND_VARIANT], 0, 1, 50);
    playerQueueDelayedHeroSound_Metropolis(p, 28, 7, 0);
}
