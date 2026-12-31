// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_effect_quad.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);

void renderDrawEffectTexTransformedStrip_Metropolis(Quad *quads, int count, const void *step, int passes, const void *matrix)
{
    float twice[3][4] __attribute__((aligned(16)));
    int i, j, k;

    for (i = 0; i < count; i++) {
        vecTransformByMatrix3_Metropolis(quads[i].pos[2], quads[i].pos[2], step);
        vecTransformByMatrix3_Metropolis(quads[i].pos[3], quads[i].pos[3], step);
    }

    /* Each pass advances one edge by two steps while the other stays in place. */
    matrixMultiply3x3_Metropolis(twice, step, step);
    for (j = 0; j < passes; j++) {
        int side = (j & 1) ? 2 : 0;
        for (k = 0; k < count; k++) {
            vecTransformByMatrix3_Metropolis(quads[k].pos[side], quads[k].pos[side], twice);
            vecTransformByMatrix3_Metropolis(quads[k].pos[side + 1], quads[k].pos[side + 1], twice);
            vaFastDrawQuadReal_Metropolis(&quads[k], matrix, 1);
        }
    }
}
