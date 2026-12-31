// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_quadword.h"

/* Accumulate a - t*a + t*b in XYZ and retain the first vector's W. */
void vecLerp3_Metropolis(float *out, const float *a, const float *b, float t)
{
    UyaQuadword start, end;
    register UyaQuadword weight __asm__("vf3");
    register int bits __asm__("$5");

    start = *(const UyaQuadword *)a;
    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(t));
    end = *(const UyaQuadword *)b;
    __asm__ ("qmtc2 %1,%0" : "=j"(weight) : "r"(bits));
    __asm__ ("vaddax.xyz ACC,%0,vf0x\n\t"
             "vmsubax.xyz ACC,%0,%2x\n\t"
             "vmaddx.xyz %0,%1,%2x"
             : "+j"(start) : "j"(end), "j"(weight));
    *(UyaQuadword *)out = start;
}
