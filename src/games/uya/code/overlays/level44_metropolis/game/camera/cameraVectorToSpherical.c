// shelf-compile-profile: g8_opt_stack_vu0_framesaves_ps2eeas

#include "metropolis_vector.h"

extern float vecLength_Metropolis(const float *vector);
extern float vecLength3_Metropolis(const float *vector);
extern float vaFastArcTan_Metropolis(float x, float y);
extern float angleSubWrapPi_Metropolis(float a, float b);

int cameraVectorToSpherical_Metropolis(float *spherical, const float *point, const float *origin)
{
    float delta[4] __attribute__((aligned(16)));
    float yaw;

    UyaQuadword v = *(const UyaQuadword *)point;
    UyaQuadword w = *(const UyaQuadword *)origin;
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(v) : "j"(w));
    storeVector(delta, v);

    spherical[1] = vaFastArcTan_Metropolis(vecLength3_Metropolis(delta), delta[2]);
    yaw = vaFastArcTan_Metropolis(delta[0], delta[1]);
    /* Retail calls the angle helper but stores the unadjusted yaw. */
    angleSubWrapPi_Metropolis(yaw, spherical[0]);
    spherical[0] = yaw;
    spherical[2] = vecLength_Metropolis(delta);
    return 0;
}
