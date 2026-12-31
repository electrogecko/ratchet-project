// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecDot3_Metropolis(const float *a, const float *b);

float mineShotSteerVelocityTowardPoint_Metropolis(const unsigned char *moby, const float *point)
{
    float vectors[2][4] __attribute__((aligned(16)));
    const unsigned char *state = *(unsigned char *const *)(moby + 0x68);

    storeDifferenceXYZ(vectors[0], point, (const float *)(moby + 0x10));
    vecNormalizeToLength_Metropolis(vectors[1], (const float *)(state + 0x20), 1.0f);
    return vecDot3_Metropolis(vectors[0], vectors[1]);
}
