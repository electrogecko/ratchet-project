// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB270

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef union {
    UyaQuadword q;
    float v[4];
} Vector;

extern int D_001DB270;
extern float vecLength3_Metropolis(Vector *);
extern float vaFastArcTan_Metropolis(float, float);
extern void matrixFromEuler4x4_Metropolis(Vector *, Vector *);
extern void vecScale_Metropolis(Vector *, Vector *, float);
extern void func_00450B28(Vector *, int, unsigned int, int, int, float);

void swingshotOrbDrawCallback_Metropolis(u8 *obj)
{
    float *state = *(float **)(obj + 104);
    Vector matrix[4], angles, axis;

    if (!state || !obj[49])
        return;

    state[16] += 0.1f;
    if (state[16] >= 7.0f)
        state[16] -= 7.0f;

    axis.q = *(UyaQuadword *)(obj + 208);
    angles.v[0] = 0.0f;
    angles.v[1] = -vaFastArcTan_Metropolis(vecLength3_Metropolis(&axis), axis.v[2]) + (-1.57079637f);
    angles.v[2] = vaFastArcTan_Metropolis(axis.v[0], axis.v[1]);
    angles.v[3] = 1.0f;
    matrixFromEuler4x4_Metropolis(matrix, &angles);

    vecScale_Metropolis(&axis, &axis, 2.5f);
    addLoadedOffset(matrix[3].v, (float *)(obj + 16), axis.v);
    vecScale_Metropolis(&matrix[2], &matrix[2], 2.5f);
    func_00450B28(matrix, D_001DB270, 0x80084010, 5, 1, state[16]);

    vecScale_Metropolis(&matrix[2], &matrix[2], -1.0f);
    axis.q = *(UyaQuadword *)(obj + 208);
    vecScale_Metropolis(&axis, &axis, -2.5f);
    storeLoadedSumXYZ(matrix[3].v, (float *)(obj + 16), axis.v);
    func_00450B28(matrix, D_001DB270, 0x80084010, 5, 1, state[16]);
}
