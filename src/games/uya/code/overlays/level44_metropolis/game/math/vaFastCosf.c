// shelf-compile-profile: g8_opt_stack_vu0_scalarret_ps2eeas

#include "metropolis_quadword.h"

/* Run the VU0 cosine microprogram and wait for its scalar result. */
float vaFastCosf_Metropolis(float angle)
{
    float result;
    register unsigned int raw __asm__("$1");
    register UyaQuadword vector __asm__("vf1");

    __asm__ ("mfc1 %0,%1" : "=r"(raw) : "f"(angle));
    __asm__ ("qmtc2 %1,%0" : "=j"(vector) : "r"(raw));
    __asm__ volatile ("vcallms 0xDA0" : "+j"(vector));
    __asm__ volatile ("qmfc2.i %0,%1" : "=r"(raw) : "j"(vector));
    __asm__ ("mtc1 %1,%0" : "=f"(result) : "r"(raw));
    return result;
}
