#ifndef UYA_METROPOLIS_TRANSPOSE_H
#define UYA_METROPOLIS_TRANSPOSE_H

#include "metropolis_matrix.h"

/* Interleave X and Y, then Z and zero. Combining doublewords yields
 * three transposed columns with W cleared. Read before writing so
 * the same matrix can serve as source and destination. */
static inline void transposeBasis(UyaQuadword *out, const UyaQuadword *in, int full)
{
    register UyaQuadword x __asm__("$8") = in[0];
    register UyaQuadword y __asm__("$9") = in[1];
    register UyaQuadword z __asm__("$10") = in[2];
    register UyaQuadword xyLow __asm__("$12");
    register UyaQuadword xyHigh __asm__("$13");
    register UyaQuadword zLow __asm__("$14");
    register UyaQuadword zHigh __asm__("$15");

    if (!full)
        __asm__ (".p2align 3" : "+r"(x), "+r"(y), "+r"(z));
    __asm__ ("pextlw %0,%1,%2" : "=r"(xyLow) : "r"(y), "r"(x));
    if (full)
        out[3] = homogeneousOrigin;
    __asm__ ("pextuw %0,%1,%2" : "=r"(xyHigh) : "r"(y), "r"(x));
    __asm__ ("pextlw %0,$0,%1" : "=r"(zLow) : "r"(z));
    __asm__ ("pextuw %0,$0,%1" : "=r"(zHigh) : "r"(z));

    x = __builtin_pcpyld(zLow, xyLow);
    y = __builtin_pcpyud(xyLow, zLow);
    out[0] = x;
    z = __builtin_pcpyld(zHigh, xyHigh);
    out[1] = y;
    __asm__ (".p2align 3" : "+r"(z) : : "memory");
    out[2] = z;
}

#endif
