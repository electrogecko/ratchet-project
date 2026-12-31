// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vaFastCosf_Metropolis(float angle);

void vecBlendByCosine_Metropolis(float *out, const float *first, const float *last, float t)
{
    float delta[4] __attribute__((aligned(16)));
    float amount;

    if (t == 0.0f) {
        *(UyaQuadword *)out = *(const UyaQuadword *)first;
    } else if (t == 1.0f) {
        *(UyaQuadword *)out = *(const UyaQuadword *)last;
    } else {
        amount = (1.0f - vaFastCosf_Metropolis(t * 3.14159274f)) * 0.5f;
        storeLoadedDifferenceXYZ(delta, last, first);
        vecScale_Metropolis(delta, delta, amount);
        storeLoadedSumXYZ(out, first, delta);
    }
}
