// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

/* Take the minimum across all four lanes, including W. */
void vecMin3_Metropolis(float *out, const float *a, const float *b)
{
    UyaQuadword result = *(const UyaQuadword *)a;

    __asm__ ("vmini.xyzw %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)b));
    /* Align the return and its delay slot as a pair. */
    __asm__ (".p2align 3" : "+j"(result));
    *(UyaQuadword *)out = result;
}
