// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int vaCollLineFix_Metropolis(float *start, float *end, int mask, void *ignore, int flags);
extern int vaCollHotspot_Metropolis(void);

void guiResolvePlayerRelativeVector_Metropolis(void *player, const float *origin, float *out)
{
    float probe[2][4] __attribute__((aligned(16)));
    UyaQuadword axis;

    if (player && *(const short *)((const unsigned char *)player + 728)) {
        const unsigned char *state = *(const unsigned char *const *)((const unsigned char *)player + 9508);
        *(UyaQuadword *)out = *(const UyaQuadword *)(state + 224);
        vecNormalizeToLength_Metropolis(probe[0], out, 0.1f);
        storeLoadedSumXYZ(probe[0], probe[0], origin);
        vecNormalizeToLength_Metropolis(probe[1], out, -6.0f);
        storeLoadedSumXYZ(probe[1], probe[1], origin);
        if (vaCollLineFix_Metropolis(probe[0], probe[1], 2, 0, 0) && vaCollHotspot_Metropolis() == 2)
            return;
    }
    /* Rotating vf0 yields the positive Z axis. */
    __asm__ ("vmr32.xyzw %0,vf0" : "=j"(axis));
    storeVector(out, axis);
}
