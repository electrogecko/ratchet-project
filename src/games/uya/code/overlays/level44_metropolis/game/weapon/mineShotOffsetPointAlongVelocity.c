// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void mineShotOffsetPointAlongVelocity_Metropolis(const unsigned char *moby, float *point, float distance)
{
    const unsigned char *state = *(unsigned char *const *)(moby + 0x68);
    float step[4] __attribute__((aligned(16)));

    if (*(const short *)(state + 0x36) != -1) {
        point[2] += distance;
    } else {
        vecNormalizeToLength_Metropolis(step, (const float *)(state + 0x20), distance);
        addOffset(point, point, step);
    }
}
