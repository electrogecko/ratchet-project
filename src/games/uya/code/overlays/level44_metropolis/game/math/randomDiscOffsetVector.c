// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern float randomAngleRadians_Metropolis(void);
extern float randomRadiusFalloff_Metropolis(float radius);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);

void randomDiscOffsetVector_Metropolis(float radius, float *out)
{
    float angle = randomAngleRadians_Metropolis();
    float distance = randomRadiusFalloff_Metropolis(radius);

    clearQuadword(out);
    out[0] = vaFastCosf_Metropolis(angle) * distance;
    out[1] = vaFastSinf_Metropolis(angle) * distance;
}
