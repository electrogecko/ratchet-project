// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Each column weights the three columns of the left matrix. */
static inline UyaQuadword transformColumn(UyaQuadword x, UyaQuadword y, UyaQuadword z,
                                          UyaQuadword weights)
{
    __asm__ ("vmulax.xyzw ACC,%1,%0x\n\t"
             "vmadday.xyzw ACC,%2,%0y\n\t"
             "vmaddz.xyzw %0,%3,%0z"
             : "+j"(weights) : "j"(x), "j"(y), "j"(z));
    return weights;
}

void matrixMultiply3x3_Metropolis(float *matrix, const float *left, const float *right)
{
    UyaQuadword *out = (UyaQuadword *)matrix;
    const UyaQuadword *a = (const UyaQuadword *)left;
    const UyaQuadword *b = (const UyaQuadword *)right;
    register UyaQuadword x __asm__("vf4") = a[0];
    register UyaQuadword y __asm__("vf5") = a[1];
    register UyaQuadword z __asm__("vf6") = a[2];
    register UyaQuadword first __asm__("vf1") = b[0];
    register UyaQuadword second __asm__("vf2") = b[1];
    register UyaQuadword third __asm__("vf3") = b[2];

    first = transformColumn(x, y, z, first);
    second = transformColumn(x, y, z, second);
    third = transformColumn(x, y, z, third);
    /* Start the result stores on an eight-byte boundary. */
    __asm__ (".p2align 3" : "+j"(first), "+j"(second), "+j"(third));
    out[0] = first;
    out[1] = second;
    out[2] = third;
}
