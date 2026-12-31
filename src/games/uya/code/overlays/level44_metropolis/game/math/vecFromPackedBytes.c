// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

/* Zero-extend each byte to a word before converting the four lanes to floats. */
void vecFromPackedBytes_Metropolis(float *out, unsigned int packed)
{
    UyaQuadword wide, result;

    __asm__ ("pextlb %0,$0,%1" : "=r"(wide) : "r"(packed));
    __asm__ ("pextlh %0,$0,%0" : "+r"(wide));
    __asm__ ("qmtc2 %1,%0" : "=j"(result) : "r"(wide));
    __asm__ ("vitof0.xyzw %0,%0" : "+j"(result));
    *(UyaQuadword *)out = result;
}
