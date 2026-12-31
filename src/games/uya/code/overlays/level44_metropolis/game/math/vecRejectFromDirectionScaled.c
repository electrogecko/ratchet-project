// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void vecRejectFromDirectionScaled_Metropolis(float *out, const float *src, const float *direction, float scale)
{
    float temp[2][4] __attribute__((aligned(16)));
    float projection;

    vecNormalizeToLength_Metropolis(temp[1], direction, 1.0f);
    projection = vecDot3_Metropolis(temp[1], src);
    vecScale_Metropolis(temp[0], temp[1], projection * scale);
    subtractOffset(out, src, temp[0]);
}
