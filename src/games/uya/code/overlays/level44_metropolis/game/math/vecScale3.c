// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector_scale.h"

/* Scale all four lanes, including W. */
void vecScale3_Metropolis(float *out, const float *src, float scale)
{
    UyaQuadword value;
    UyaQuadword factor = loadScaleOperands(src, scale, &value);

    __asm__ ("vmulx.xyzw %0,%0,%1x" : "+j"(value) : "j"(factor));
    *(UyaQuadword *)out = value;
}
