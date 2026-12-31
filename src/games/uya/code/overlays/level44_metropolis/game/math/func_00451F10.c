// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

/* Broadcast the W component of vf0 to produce four ones. */
void func_00451F10(float *out)
{
    UyaQuadword ones;

    __asm__ ("vmaxw.xyzw %0,vf0,vf0w" : "=j"(ones));
    /* Align the return and its delay slot as a pair. */
    __asm__ (".p2align 3" : "+j"(ones));
    *(UyaQuadword *)out = ones;
}
