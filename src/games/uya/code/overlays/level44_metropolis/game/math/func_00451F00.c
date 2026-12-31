// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_quadword.h"

/* Take the absolute value of each of the four lanes. */
void func_00451F00(UyaQuadword *out, const UyaQuadword *src)
{
    UyaQuadword result = *src;
    __asm__ ("vabs.xyzw %0,%0" : "+j"(result));
    *out = result;
}
