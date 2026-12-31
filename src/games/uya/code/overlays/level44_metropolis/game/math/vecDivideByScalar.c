// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector_scale.h"

/* Wait for the reciprocal in Q before scaling XYZ. */
void vecDivideByScalar_Metropolis(float *out, const float *src, float scale)
{
    UyaQuadword value;
    UyaQuadword factor = loadScaleOperands(src, scale, &value);

    __asm__ ("vdiv Q,vf0w,%1x\n\t"
             "vwaitq\n\t"
             "vmulq.xyz %0,%0,Q" : "+j"(value) : "j"(factor));
    *(UyaQuadword *)out = value;
}
