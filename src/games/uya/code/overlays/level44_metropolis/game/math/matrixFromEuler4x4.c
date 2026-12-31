// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas

#include "metropolis_matrix.h"

void matrixFromEuler4x4_Metropolis(float *matrix, const float *angles)
{
    fromEuler((UyaQuadword *)matrix, (const UyaQuadword *)angles, 1);
}
