// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void cameraUpdateForwardProjectionRequest_Metropolis(void *camera, const float *direction);

void cameraUpdateForwardProjectionFromTarget_Metropolis(unsigned char *camera, const float *target)
{
    float delta[4] __attribute__((aligned(16)));

    storeLoadedDifferenceXYZ(delta, target,
                             (float *)(*(unsigned char **)(camera + 0x70) + 0x60));
    cameraUpdateForwardProjectionRequest_Metropolis(camera, delta);
}
