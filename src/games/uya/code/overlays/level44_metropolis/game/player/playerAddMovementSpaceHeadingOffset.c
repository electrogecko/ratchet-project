// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const void *angles);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);

void playerAddMovementSpaceHeadingOffset_Metropolis(const unsigned char *player,
                                              float *out, const float *src, float distance)
{
    float matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int mode = player[0x1A06];

    switch (mode) {
    case 0:
        *(UyaQuadword *)out = *(const UyaQuadword *)src;
        out[0] += vaFastCosf_Metropolis(*(float *)(*(unsigned char *const *)(player + 0x2524) + 0xF8)) * distance;
        out[1] += vaFastSinf_Metropolis(*(float *)(*(unsigned char *const *)(player + 0x2524) + 0xF8)) * distance;
        break;
    case 1:
    case 2:
        offset[0] = vaFastCosf_Metropolis(0.0f) * distance;
        offset[1] = vaFastSinf_Metropolis(0.0f) * distance;
        offset[2] = 0.0f;
        matrixFromEuler4x4_Metropolis(matrix, *(unsigned char *const *)(player + 0x2524) + 0xF0);
        vecTransformByMatrix4_Metropolis(offset, offset, matrix);
        addOffset(out, src, offset);
        break;
    }
}
