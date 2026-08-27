#include "uya_overlay_types.h"

extern void guberEventCreateForMoby_Metropolis(void *guber, int eventType, int unk, int timeout);

void oClass0cbeQueuePathActivateEvent_Metropolis(void *guber)
{
    register int r_a1 __asm__("$5") = 2;
    __asm__ volatile("" : "+r"(r_a1));
    guberEventCreateForMoby_Metropolis(guber, r_a1, 0, 250);
}

void oClass0cbeFunctionSlot08NoOp_Metropolis(void)
{
}
