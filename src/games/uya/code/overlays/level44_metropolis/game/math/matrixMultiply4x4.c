// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_ps2eeas

#include "metropolis_quadword.h"

/* Cache all four left columns before overwriting any output. The EE uses signed addi for column strides. */

void matrixMultiply4x4_Metropolis(float *matrix, const float *left, const float *right)
{
    register UyaQuadword *out __asm__("$4") = (UyaQuadword *)matrix;
    const UyaQuadword *a = (const UyaQuadword *)left;
    register const UyaQuadword *b __asm__("$6") = (const UyaQuadword *)right;
    register UyaQuadword x __asm__("vf4") = a[0];
    register UyaQuadword y __asm__("vf5") = a[1];
    register UyaQuadword z __asm__("vf6") = a[2];
    register UyaQuadword w __asm__("vf7") = a[3];
    register const UyaQuadword *end __asm__("$7");

    __asm__ ("addi %0,%1,64" : "=r"(end) : "r"(b));
    do {
        register UyaQuadword v __asm__("vf8") = *b;
        register UyaQuadword result __asm__("vf9");

        __asm__ ("addi %0,%0,16" : "+r"(b));
        __asm__ ("vmulax.xyzw ACC,%1,%5x\n\t"
                 "vmadday.xyzw ACC,%2,%5y\n\t"
                 "vmaddaz.xyzw ACC,%3,%5z\n\t"
                 "vmaddw.xyzw %0,%4,%5w"
                 : "=j"(result) : "j"(x), "j"(y), "j"(z), "j"(w), "j"(v));
        *out = result;
        __asm__ ("addi %0,%0,16" : "+r"(out));
    } while (b != end);
}
