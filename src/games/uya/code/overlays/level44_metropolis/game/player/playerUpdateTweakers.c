/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Player Subsystem: Player Tweakers Iteration
 *
 * Sweeps twelve 0xB0-byte tweaker records updating player tweaker controllers.
 */

#define P_TWEAKERS      0x760
#define P_TWEAKER_LATCH 0x24A2
#define P_TWEAKER_COUNT 12
#define P_TWEAKER_STRIDE 0xB0

void playerUpdateTweaker_Metropolis(void *p, void *tweaker);

void playerUpdateTweakers_Metropolis(unsigned char *p)
{
    unsigned char *tweaker = p + P_TWEAKERS;
    int i;

    *(short *)(p + P_TWEAKER_LATCH) = 0;
    for (i = P_TWEAKER_COUNT - 1; i >= 0; i--) {
        playerUpdateTweaker_Metropolis(p, tweaker);
        tweaker += P_TWEAKER_STRIDE;
    }
}
