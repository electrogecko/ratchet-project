// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern void transformRotateAboutPivotOffset_Metropolis(void *transform, const float *offset, float x, float y, float z);

void transformRotateAboutDefaultVerticalPivot_Metropolis(void *transform, float x, float y, float z)
{
    float offset[4] __attribute__((aligned(16)));

    clearQuadword(offset);
    offset[2] = 0.6f;
    transformRotateAboutPivotOffset_Metropolis(transform, offset, x, y, z);
}
