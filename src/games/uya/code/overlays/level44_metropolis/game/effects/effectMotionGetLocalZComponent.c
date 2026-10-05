/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern void effectMotionTransformVectorToMobyLocal_Metropolis(void *moby, float *out,
                                                              const float *v, void *ctx);

float effectMotionGetLocalZComponent_Metropolis(void *moby, const float *v, void *ctx)
{
    float local[4];

    effectMotionTransformVectorToMobyLocal_Metropolis(moby, local, v, ctx);
    return local[2];
}
