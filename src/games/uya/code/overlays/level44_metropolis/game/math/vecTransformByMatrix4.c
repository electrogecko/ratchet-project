// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_transform.h"

void vecTransformByMatrix4_Metropolis(float *out, const float *src, const float *matrix)
{
    transformVector(out, src, matrix, 1);
}
