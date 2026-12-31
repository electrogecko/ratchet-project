#ifndef UYA_METROPOLIS_METRIC_H
#define UYA_METROPOLIS_METRIC_H

#include "metropolis_quadword.h"

enum { MEASURE_VECTOR, MEASURE_DIFFERENCE };
enum { MEASURE_XY, MEASURE_XYZ };
enum { MEASURE_SQUARED, MEASURE_ROOT };

/* The original XY length computes Z squared but omits it in the sum. */
static inline float vectorMeasure(const float *a, const float *b, int difference,
                                  int includeZ, int root)
{
    union { unsigned int bits; float scalar; } result;
    register unsigned int raw __asm__("$4");
    register UyaQuadword value __asm__("vf1") = *(const UyaQuadword *)a;
    register UyaQuadword other __asm__("vf2");
    register UyaQuadword ones __asm__("vf3");

    if (difference)
        other = *(const UyaQuadword *)b;
    if (includeZ) {
        if (difference)
            __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(ones));
        else
            __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(other));
    }
    if (difference && !includeZ) {
        __asm__ ("vsub.xy %0,%0,%1" : "+j"(value) : "j"(other));
        __asm__ ("vmul.xy %0,%0,%0" : "+j"(value));
    } else {
        if (difference)
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(value) : "j"(other));
        __asm__ ("vmul.xyz %0,%0,%0" : "+j"(value));
    }
    if (includeZ) {
        __asm__ ("vadday.x ACC,%0,%0y\n\t"
                 "vmaddz.x %0,%1,%0z" : "+j"(value) : "j"(difference ? ones : other));
    } else {
        __asm__ ("vaddy.x %0,%0,%0y" : "+j"(value));
    }

    if (root)
        __asm__ ("vsqrt Q,%0x\n\t"
                 "vwaitq\n\t"
                 "vaddq.x %0,vf0,Q" : "+j"(value));
    __asm__ ("qmfc2 %0,%1" : "=r"(raw) : "j"(value));
    __asm__ (".p2align 3" : "+r"(raw));
    result.bits = raw;
    return result.scalar;
}

#endif
