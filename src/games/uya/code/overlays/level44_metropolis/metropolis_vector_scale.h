#ifndef UYA_METROPOLIS_VECTOR_SCALE_H
#define UYA_METROPOLIS_VECTOR_SCALE_H

#include "metropolis_quadword.h"

/* The EE passes a scalar from the FPU to VU0 through the assembler
 * temporary. Load the independent input vector during that transfer. */
static inline UyaQuadword loadScaleOperands(const float *src, float scale, UyaQuadword *value)
{
    register int bits __asm__("$1");
    UyaQuadword factor;

    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(scale));
    *value = *(const UyaQuadword *)src;
    __asm__ ("qmtc2 %1,%0" : "=j"(factor) : "r"(bits));
    return factor;
}

#endif
