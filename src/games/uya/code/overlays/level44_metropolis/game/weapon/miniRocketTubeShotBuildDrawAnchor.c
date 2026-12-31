// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);

void miniRocketTubeShotBuildDrawAnchor_Metropolis(const unsigned char *shot, float *out)
{
    float anchor[4] __attribute__((aligned(16)));

    *(UyaQuadword *)anchor = 0;
    anchor[0] = -0.4f;
    anchor[3] = 1.0f;
    vecTransformByMatrix3_Metropolis(anchor, anchor, shot + 0xC0);
    storeSumXYZ(out, anchor, (const float *)(shot + 0x10));
}
