// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern unsigned char *mobyGetPVarStateObject_Metropolis(const unsigned char *moby);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void effectHandleBuildDirectionToTarget_Metropolis(
    const unsigned char *moby, const float *target, float *out, float distance)
{
    float temp[2][4] __attribute__((aligned(16)));
    const unsigned char *state = mobyGetPVarStateObject_Metropolis(moby);

    if (state) {
        vecScale_Metropolis(temp[1], (const float *)(moby + 0xE0), *(const float *)(state + 0x10));
        storeSumXYZ(temp[0], (const float *)(moby + 0x10), temp[1]);
    } else {
        *(UyaQuadword *)temp[0] = *(const UyaQuadword *)(moby + 0x10);
    }
    storeLoadedDifferenceXYZ(out, temp[0], target);
    vecNormalizeToLength_Metropolis(out, out, distance);
}
