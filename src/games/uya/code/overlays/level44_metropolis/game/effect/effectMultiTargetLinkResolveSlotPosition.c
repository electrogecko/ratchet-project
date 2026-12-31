// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);

void effectMultiTargetLinkResolveSlotPosition_Metropolis(float *out, const unsigned char *moby)
{
    const unsigned char *state = *(unsigned char *const *)(moby + 0x68);

    vecTransformByMatrix3_Metropolis(out, (const float *)(state + 0x20), moby + 0xC0);
    storeSumXYZ(out, out, (const float *)(moby + 0x10));
}
