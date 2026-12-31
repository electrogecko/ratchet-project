// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern unsigned char *mobyGetPVarStateObject_Metropolis(const unsigned char *moby);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void effectHandleBuildOffsetEndpoint_Metropolis(const unsigned char *moby, float *out, const unsigned char *state)
{
    if (!state)
        state = mobyGetPVarStateObject_Metropolis(moby);
    if (!state) {
        *(UyaQuadword *)out = *(const UyaQuadword *)(moby + 0x10);
        return;
    }
    vecNormalizeToLength_Metropolis(out, (const float *)(moby + 0xE0), *(const float *)(state + 0x10));
    addOffset(out, out, (const float *)(moby + 0x10));
}
