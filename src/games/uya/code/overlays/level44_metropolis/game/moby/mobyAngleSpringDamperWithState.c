// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_angle_spring.h"

void mobyAngleSpringDamperWithState_Metropolis(
    unsigned char *moby, float target, float *vel, float k, float damp, float maxVel)
{
    float diff = angleSubWrapPi_Metropolis(target, *(float *)(moby + 0xF8));
    updateSpringVelocity(diff, vel, k, damp, maxVel);
    *(float *)(moby + 0xF8) = angleAddWrapPi_Metropolis(*(float *)(moby + 0xF8), *vel);
}
