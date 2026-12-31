// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_transpose.h"

void matrixTranspose3x3To4x4_Metropolis(float *out, const float *src)
{
    transposeBasis((UyaQuadword *)out, (const UyaQuadword *)src, 1);
}
