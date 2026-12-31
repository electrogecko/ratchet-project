// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"

extern int playerProbeNearestActiveCollisionVolume_Metropolis(const float *point, int mask);

int weaponPickup1af3PlayerAnchorPassesProbe_Metropolis(const float *point)
{
    float pos[4] __attribute__((aligned(16)));
    int result;

    *(UyaQuadword *)pos = *(const UyaQuadword *)point;
    pos[3] = 1.0f;
    result = playerProbeNearestActiveCollisionVolume_Metropolis(pos, 0);
    /* A negative complement indicates a nonnegative probe result. */
    result = ~result;
    __asm__ ("slti %0,%0,0" : "+r"(result));
    return result;
}
