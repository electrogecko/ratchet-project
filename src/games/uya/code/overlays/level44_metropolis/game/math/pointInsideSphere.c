// shelf-compile-profile: g8_opt_stack_nosched12_sphereresult_ps2eeas

#include "metropolis_quadword.h"

int func_00452158(const float *point, const float *sphere)
{
    register UyaQuadword delta __asm__("vf1") = *(const UyaQuadword *)point;
    register UyaQuadword center __asm__("vf2") = *(const UyaQuadword *)sphere;
    register UyaQuadword ones __asm__("vf3");
    register unsigned long raw __asm__("$4");
    register int result __asm__("$2");

    /* Compare squared distance against the squared radius in sphere.w. */
    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(ones));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(center));
    __asm__ ("vmul.w %0,%0,%0" : "+j"(center));
    __asm__ ("vmul.xyz %0,%0,%0" : "+j"(delta));
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddz.x %0,%1,%0z" : "+j"(delta) : "j"(ones));
    __asm__ ("vsubw.x %0,%0,%1w" : "+j"(delta) : "j"(center));
    __asm__ ("qmfc2 %0,%1" : "=r"(raw) : "j"(delta));

    /* Move the signed X lane into the upper half for a 64-bit test. */
    raw <<= 32;
    __asm__ (".p2align 3" : "+r"(raw));
    result = 0;
    if ((long)raw <= 0) {
        result = 1;
        __asm__ (".p2align 3" : "+r"(result));
    }
    return result;
}
