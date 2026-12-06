/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern void *g_deferredCallbackFns_Metropolis[64];
extern void *g_deferredCallbackArgs_Metropolis[64];

void queueDeferredCallback_Metropolis(void *fn, void *arg)
{
    int count = *(int *)0x248088;

    if (count < 64) {
        g_deferredCallbackFns_Metropolis[count] = fn;
        g_deferredCallbackArgs_Metropolis[count] = arg;
        *(int *)0x248088 = count + 1;
    }
}
