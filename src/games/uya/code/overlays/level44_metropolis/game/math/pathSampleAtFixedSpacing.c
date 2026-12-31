// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

/* The first 16 bytes hold the path header. Truncation toward zero lets
 * progress in (-spacing, 0) extrapolate before the first point. */
void func_0049AA90(void *path, int *index, float *distance, UyaQuadword *out,
                   float progress, float spacing)
{
    /* The EE writes both intermediate vectors to a second stack slot. */
    volatile UyaQuadword scratch;
    float temp[4] __attribute__((aligned(16)));
    float (*points)[4] = (float (*)[4])path;
    int i = (int)(progress / spacing);

    *index = i;
    if (i >= *(int *)path - 1) {
        *index = *(int *)path - 1;
        goto clamp;
    } else if (i < 0) {
        *index = 0;
clamp:
        *distance = 0.0f;
        *out = *(UyaQuadword *)points[*index + 1];
        return;
    } else {
        *distance = progress - i * spacing;
        storeLoadedDifferenceXYZ(temp, points[*index + 2], points[*index + 1]);
        scratch = *out = *(UyaQuadword *)temp;
        vecNormalizeToLength_Metropolis((float *)out, (float *)out, *distance);
        storeLoadedSumXYZ(temp, (float *)out, points[*index + 1]);
        scratch = *out = *(UyaQuadword *)temp;
    }
}
