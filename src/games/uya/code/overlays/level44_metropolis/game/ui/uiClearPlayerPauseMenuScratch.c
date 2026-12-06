/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern void *memset(void *dst, int c, unsigned int n);
extern unsigned char D_2B2630[4][0x200];

void uiClearPlayerPauseMenuScratch_Metropolis(int player)
{
    memset(D_2B2630[player], 0, 0x200);
}
