// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

/* Shift each halfword into the high half of a word and sign-extend it. */
void vecFromPackedShorts_Metropolis(float *out, unsigned long packed)
{
    UyaQuadword wide, result;

    __asm__ ("pextlh %0,%1,$0" : "=r"(wide) : "r"(packed));
    __asm__ ("psraw %0,%0,16" : "+r"(wide));
    __asm__ ("qmtc2 %1,%0" : "=j"(result) : "r"(wide));
    __asm__ ("vitof0.xyzw %0,%0" : "+j"(result));
    *(UyaQuadword *)out = result;
}
