// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_cubic_xyz.h"

void func_00475240(
    float *out, const float *start, const float *end,
    const float *prev, const float *next, float t)
{
    interpolateCubicXYZ(out, start, end, prev, next, t);
}
