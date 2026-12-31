// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_angle_spring.h"

float mobyAngleSpringDamper_Metropolis(
    float cur, float target, float *vel, float k, float damp, float maxVel)
{
    float diff = angleSubWrapPi_Metropolis(target, cur);
    updateSpringVelocity(diff, vel, k, damp, maxVel);
    return angleAddWrapPi_Metropolis(cur, *vel);
}
