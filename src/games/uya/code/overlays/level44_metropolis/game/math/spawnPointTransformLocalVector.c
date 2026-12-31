// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const float *matrix);
extern unsigned char *D_00248680;

int spawnPointTransformLocalVector_Metropolis(const float *point, int index, float *out)
{
    float v[2][4] __attribute__((aligned(16)));
    unsigned char *spawn;

    if (index == -1)
        return 0;
    spawn = D_00248680 + index * 128;
    storeLoadedDifferenceXYZ(v[0], point, (const float *)(spawn + 48));
    v[0][3] = 0;
    vecTransformByMatrix3_Metropolis(v[1], v[0], (const float *)(spawn + 64));

    /* The optional output also receives points outside the box. */
    if (out)
        *(UyaQuadword *)out = *(UyaQuadword *)v[1];
    if (v[1][0] >= -1.0f && v[1][0] <= 1.0f &&
        v[1][1] >= -1.0f && v[1][1] <= 1.0f &&
        v[1][2] >= -1.0f && v[1][2] <= 1.0f)
        return 1;
    return 0;
}
