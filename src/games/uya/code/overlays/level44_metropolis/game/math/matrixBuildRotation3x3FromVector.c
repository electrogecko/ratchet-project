// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas

#include "metropolis_matrix.h"

void matrixBuildRotation3x3FromVector_Metropolis(const float *direction, float *matrix)
{
    fromDirection((const UyaQuadword *)direction, (UyaQuadword *)matrix, 0);
}
