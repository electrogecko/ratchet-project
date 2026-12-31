// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern void matrixTranspose3x3To4x4_Metropolis(float *, const float *);
extern void vecTransformByMatrix4_Metropolis(float *, const float *, const float *);

float matrixTransformDeltaComponent_Metropolis(const float *from, const float *matrix, const float *to, int component)
{
    Vec delta, result;
    float inverse[16] __attribute__((aligned(16)));
    int axis = component;
    float *m = inverse;
    float *p = result;

    storeLoadedDifferenceXYZ(delta, to, from);
    matrixTranspose3x3To4x4_Metropolis(m, matrix);
    vecTransformByMatrix4_Metropolis(p, delta, m);
    return p[axis];
}
