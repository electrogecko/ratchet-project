// shelf-compile-profile: g8_opt_stack_nosched1_nodelay_ps2eeas

#include "metropolis_matrix.h"

void matrixInitIdentity3x3_Metropolis(float *matrix)
{
    initIdentity((UyaQuadword *)matrix, 0);
}
