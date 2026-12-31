#ifndef UYA_METROPOLIS_TRANSFORM_H
#define UYA_METROPOLIS_TRANSFORM_H

#include "metropolis_matrix.h"

/* For a three-column basis, use vf0 as the implicit fourth column.
 * This preserves the input W when the three basis columns have W = 0. */
static inline void transformVector(float *out, const float *src, const float *matrix, int full)
{
    const UyaQuadword *basis = (const UyaQuadword *)matrix;
    register UyaQuadword v __asm__("vf5") = *(const UyaQuadword *)src;
    register UyaQuadword x __asm__("vf1") = basis[0];
    register UyaQuadword y __asm__("vf2") = basis[1];
    register UyaQuadword z __asm__("vf3") = basis[2];
    register UyaQuadword origin __asm__("vf4");
    register UyaQuadword result __asm__("vf6");

    if (full) {
        origin = basis[3];
        __asm__ (".p2align 3" : "+j"(origin));
    }
    __asm__ ("vmulax.xyzw ACC,%1,%5x\n\t"
             "vmadday.xyzw ACC,%2,%5y\n\t"
             "vmaddaz.xyzw ACC,%3,%5z\n\t"
             "vmaddw.xyzw %0,%4,%5w"
             : "=j"(result)
             : "j"(x), "j"(y), "j"(z), "j"(full ? origin : homogeneousOrigin), "j"(v));
    *(UyaQuadword *)out = result;
}

#endif
