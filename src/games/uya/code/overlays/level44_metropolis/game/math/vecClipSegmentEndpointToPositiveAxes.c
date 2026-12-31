// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern void vecScale_Metropolis(float *, const float *, float);

void vecClipSegmentEndpointToPositiveAxes_Metropolis(const float *start, float *end)
{
    Vec origin, delta;
    int i;
    float *o = origin;
    float *p = delta;

    /* Each clip uses the original start and the previously clipped end. */
    *(UyaQuadword *)origin = *(UyaQuadword *)start;
    for (i = 0; i < 3; ++i) {
        if (end[i] < 0) {
            storeLoadedDifferenceXYZ(delta, end, o);
            {
                float ratio = (o[i] - 0.1f) / p[i];
                __asm__("abs.s %0,%1" : "=f"(ratio) : "f"(ratio));
                vecScale_Metropolis(p, p, ratio);
            }
            storeLoadedSumXYZ(end, o, delta);
        }
    }
}
