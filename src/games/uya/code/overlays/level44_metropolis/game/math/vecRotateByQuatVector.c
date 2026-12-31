// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* IEEE single-precision sqrt(2), shared by the two cross products. */
#define SQRT_TWO_BITS 0x3FB504F3u

void vecRotateByQuatVector_Metropolis(float *out, const float *vector, const float *rotation)
{
    register UyaQuadword q __asm__("vf4");
    register UyaQuadword v __asm__("vf5");
    register UyaQuadword temp __asm__("vf6");
    register unsigned int scale __asm__("$8");

    q = *(const UyaQuadword *)rotation;
    scale = SQRT_TWO_BITS & 0xFFFF0000u;
    v = *(const UyaQuadword *)vector;
    __asm__ ("ori %0,%0,%1" : "+r"(scale) : "i"(SQRT_TWO_BITS & 0xFFFFu));
    __asm__ ("qmtc2 %1,%0" : "=j"(temp) : "r"(scale));
    __asm__ ("vmulx.xyzw %0,%0,%1x" : "+j"(q) : "j"(temp));

    __asm__ ("vopmula.xyz ACC,%1,%2\n\t"
             "vmaddaw.xyz ACC,%2,%1w\n\t"
             "vopmsub.xyz %0,%2,%1" : "=j"(temp) : "j"(q), "j"(v));
    __asm__ ("vopmula.xyz ACC,%1,%2\n\t"
             "vmaddaw.xyz ACC,%0,vf0w\n\t"
             "vopmsub.xyz %0,%2,%1" : "+j"(v) : "j"(q), "j"(temp));
    *(UyaQuadword *)out = v;
}
