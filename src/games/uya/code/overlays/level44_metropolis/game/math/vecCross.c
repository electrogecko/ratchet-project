// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_quadword.h"

/* The VU outer-product pair computes xyz. The fourth lane is unspecified. */
void vecCross_Metropolis(UyaQuadword *out, const UyaQuadword *a, const UyaQuadword *b)
{
    UyaQuadword result;
    __asm__ ("vopmula.xyz ACC,%2,%1\n\t"
             "vopmsub.xyz %0,%1,%2"
             : "=&j"(result) : "j"(*a), "j"(*b));
    *out = result;
}
