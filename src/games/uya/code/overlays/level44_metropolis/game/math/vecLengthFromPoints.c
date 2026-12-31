// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);
extern void springVelocityStepClamped_Metropolis(float *vel, float delta, float k, float damp, float maxVel);

float vecLengthFromPoints_Metropolis(float *position, const float *target, float *speed,
    float stiffness, float damping, float limit)
{
    float delta[4] __attribute__((aligned(16)));
    float distance, remaining, magnitude;

    storeLoadedDifferenceXYZ(delta, target, position);
    distance = vecLength_Metropolis(delta);
    springVelocityStepClamped_Metropolis(speed, distance, stiffness, damping, limit);
    vecNormalizeToLength_Metropolis(delta, delta, *speed);
    storeLoadedSumXYZ(position, position, delta);

    remaining = distance - *speed;
    __asm__ ("abs.s %0,%1" : "=f"(magnitude) : "f"(remaining));
    if (magnitude < limit * 0.01f) {
        *(UyaQuadword *)position = *(const UyaQuadword *)target;
        *speed = 0.0f;
        return *speed;
    }
    return remaining;
}
