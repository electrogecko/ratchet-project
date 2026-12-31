// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector_scale.h"

/* The first pointer is unused. The second supplies both input and output. */
void vecScaleInPlace_Metropolis(float *unused, float *src, float scale)
{
    UyaQuadword value;
    UyaQuadword factor = loadScaleOperands(src, scale, &value);

    __asm__ ("vmulx.xyz %0,%0,%1x" : "+j"(value) : "j"(factor));
    *(UyaQuadword *)src = value;
}
