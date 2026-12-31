// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Compare the sum of squared component differences with the square of the radius. */
int vecWithinDistanceSquared_Metropolis(const float *a, const float *b, float radius)
{
    register UyaQuadword delta __asm__("vf1") = *(const UyaQuadword *)a;
    register UyaQuadword other __asm__("vf2") = *(const UyaQuadword *)b;
    register UyaQuadword ones __asm__("vf3");
    register UyaQuadword limit __asm__("vf4");
    register int bits __asm__("$1");
    unsigned long raw;

    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(radius));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(other));
    __asm__ ("qmtc2 %1,%0" : "=j"(limit) : "r"(bits));
    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(ones));
    __asm__ ("vmul.x %0,%0,%0" : "+j"(limit));
    __asm__ ("vmul.xyz %0,%0,%0" : "+j"(delta));
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddaz.x ACC,%1,%0z\n\t"
             "vmsubx.x %0,%1,%2x" : "+j"(delta) : "j"(ones), "j"(limit));
    __asm__ ("qmfc2 %0,%1" : "=r"(raw) : "j"(delta));

    /* Test the sign or zero of the low float lane. */
    raw <<= 32;
    __asm__ (".p2align 3" : "+r"(raw));
    return (long)raw <= 0;
}
