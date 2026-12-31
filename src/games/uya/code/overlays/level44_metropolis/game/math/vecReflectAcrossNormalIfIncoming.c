// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_ps2eeas

#include "metropolis_quadword.h"

/* Reflect incoming vectors across a unit normal and copy outgoing vectors unchanged. */
static inline UyaQuadword sumXYZ(UyaQuadword lanes, UyaQuadword ones)
{
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddz.x %0,%1,%0z" : "+j"(lanes) : "j"(ones));
    return lanes;
}

void vecReflectAcrossNormalIfIncoming_Metropolis(float *out, const float *in, const float *normal)
{
    register UyaQuadword reversed __asm__("vf1") = *(const UyaQuadword *)in;
    register UyaQuadword n __asm__("vf2") = *(const UyaQuadword *)normal;
    register UyaQuadword ones __asm__("vf3");
    register UyaQuadword dot __asm__("vf4");
    register unsigned long raw __asm__("$1");

    __asm__ ("vsub.xyz %0,vf0,%0" : "+j"(reversed));
    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(ones));
    __asm__ ("vmul.xyz %0,%1,%1" : "=j"(dot) : "j"(n));
    dot = sumXYZ(dot, ones);
    __asm__ ("vrsqrt Q,vf0w,%1x\n\t"
             "vwaitq\n\t"
             "vmulq.xyz %0,%0,Q" : "+j"(n) : "j"(dot));

    __asm__ ("vmul.xyz %0,%1,%2" : "=j"(dot) : "j"(reversed), "j"(n));
    dot = sumXYZ(dot, ones);
    __asm__ ("qmfc2 %0,%1" : "=r"(raw) : "j"(dot));
    /* Move the low lane sign bit to the top of the EE long. */
    raw <<= 32;
    __asm__ volatile ("vmulx.xyz %0,%0,%1x" : "+j"(n) : "j"(dot));
    if ((long)raw >= 0) {
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(n) : "j"(reversed));
        __asm__ ("vadd.xyz %0,%0,%0" : "+j"(n));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(reversed) : "j"(n));
        *(UyaQuadword *)out = reversed;
    } else {
        register UyaQuadword original __asm__("$1") = *(const UyaQuadword *)in;
        *(UyaQuadword *)out = original;
    }
}
