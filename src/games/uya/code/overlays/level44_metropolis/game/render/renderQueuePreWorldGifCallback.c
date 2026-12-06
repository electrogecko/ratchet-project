/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern void *g_preWorldGifCallbackFns_Metropolis[64];
extern void *g_preWorldGifCallbackArgs_Metropolis[64];

void renderQueuePreWorldGifCallback_Metropolis(void *fn, void *arg)
{
    int count = *(int *)0x248090;

    if (count < 64) {
        g_preWorldGifCallbackFns_Metropolis[count] = fn;
        g_preWorldGifCallbackArgs_Metropolis[count] = arg;
        *(int *)0x248090 = count + 1;
    }
}
