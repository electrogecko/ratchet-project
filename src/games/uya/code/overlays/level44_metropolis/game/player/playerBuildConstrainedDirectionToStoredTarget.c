// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern float vaFastCosf_Metropolis(float angle);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void vecRotateAroundAxis_Metropolis(float *out, const float *src, const float *axis, float angle);

void playerBuildConstrainedDirectionToStoredTarget_Metropolis(
    const unsigned char *player, float *out, const float *origin,
    float length, float unused, float angle)
{
    float axis[4] __attribute__((aligned(16)));
    const float *forward = (const float *)(player + 944);
    float cosine;

    storeLoadedDifferenceXYZ(out, (const float *)(player + 4784), origin);
    vecNormalizeToLength_Metropolis(out, out, 1.0f);
    cosine = vecDot3_Metropolis(out, forward);
    if (cosine < vaFastCosf_Metropolis(angle)) {
        vecCross_Metropolis(axis, out, forward);
        vecRotateAroundAxis_Metropolis(out, forward, axis, angle);
        vecNormalizeToLength_Metropolis(out, out, length);
    } else {
        vecScale_Metropolis(out, out, length);
    }
}
