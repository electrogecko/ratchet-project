// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void guiResolvePlayerRelativeVector_Metropolis(void *player, const float *position, float *result);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void guiScaleResolvedVector_Metropolis(void *player, const float *position, float *result, float scale)
{
    float offset[4] __attribute__((aligned(16)));

    guiResolvePlayerRelativeVector_Metropolis(player, position, offset);
    vecScale_Metropolis(offset, offset, scale);
    storeDifferenceXYZ(result, result, offset);
}
