// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int vaCollLineFix_Metropolis(float *start, float *end, int mask, void *ignore, int flags);
extern int vaCollHotspot_Metropolis(void);

int collisionBuildDeltaWithOptionalLineClamp_Metropolis(float *delta, float *origin, float *target,
    int check, float factor)
{
    float end[4] __attribute__((aligned(16)));

    if (check) {
        vecNormalizeToLength_Metropolis(end, delta, -6.0f);
        storeLoadedSumXYZ(end, end, origin);
        if (!vaCollLineFix_Metropolis(origin, end, 2, 0, 0) || vaCollHotspot_Metropolis() != 2) {
            UyaQuadword axis;
            /* Rotating vf0 yields the positive Z axis. */
            __asm__ ("vmr32.xyzw %0,vf0" : "=j"(axis));
            storeVector(delta, axis);
            vecScale_Metropolis(delta, delta, factor);
            check = 0;
        }
    }
    storeLoadedDifferenceXYZ(target, target, delta);
    return check;
}
