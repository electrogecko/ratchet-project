// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern int D_00242B3C;
extern void effectMotionGetMovementAxisVector_Metropolis(void *context, float *axis, int positive);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void effectMotionOffsetAlongAxis_Metropolis(void *context, float *out, const float *src, float distance)
{
    float axis[4] __attribute__((aligned(16)));

    if (!D_00242B3C) {
        out[2] = src[2] - distance;
    } else {
        /* Retail passes this scratch vector without initializing it first. */
        effectMotionGetMovementAxisVector_Metropolis(context, axis, 0);
        vecNormalizeToLength_Metropolis(axis, axis, distance);
        addOffset(out, src, axis);
    }
}
