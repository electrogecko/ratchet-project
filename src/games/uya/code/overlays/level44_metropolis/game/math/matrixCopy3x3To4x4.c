// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas

#include "metropolis_matrix.h"

void matrixCopy3x3To4x4_Metropolis(float *matrix, const float *source)
{
    UyaQuadword *out = (UyaQuadword *)matrix;
    const UyaQuadword *src = (const UyaQuadword *)source;
    register UyaQuadword first __asm__("$1");
    UyaQuadword second, third;

    first = src[0];
    second = src[1];
    third = src[2];
    out[0] = first;
    out[1] = second;
    out[2] = third;
    out[3] = homogeneousOrigin;
}
