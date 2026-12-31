// shelf-compile-profile: g8_opt_stack_vu0_fpu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void matrixTranspose3x3To4x4_Metropolis(float *out, const float *matrix);

void func_0046AB78(unsigned char *moby, int index, const float *point, float radius, float height)
{
    unsigned char *table = *(unsigned char **)(moby + 0x98);
    float inverse[16] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));

    if (index < (*(int *)(table + 4) >> 5)) {
        float scale = 1024.0f / *(float *)(moby + 0x2C);
        table += index * 32 + 0x10;

        matrixTranspose3x3To4x4_Metropolis(inverse, (const float *)(moby + 0xC0));
        subtractLoadedOffset(local, point, (const float *)(moby + 0x10));
        vecTransformByMatrix4_Metropolis(local, local, inverse);
        vecScale_Metropolis(local, local, scale);
        *(UyaQuadword *)(table + 0x10) = *(UyaQuadword *)local;
        *(float *)(table + 4) = height * scale;
        *(float *)(table + 0x1C) = radius * scale;
    }
}
