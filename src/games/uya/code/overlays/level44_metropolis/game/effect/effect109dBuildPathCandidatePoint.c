// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float func_003E7CB0(int count, float length, float step);

void effect109dBuildPathCandidatePoint_Metropolis(const unsigned char *moby, float *point, float step)
{
    unsigned char *state = *(unsigned char *const *)(moby + 0x68);
    float *direction = (float *)(state + 0x110);
    float size;

    /* Flatten the stored direction before computing the path length. */
    *(float *)(state + 0x118) = 0.0f;
    size = vecLength_Metropolis(direction);
    size = func_003E7CB0(*(int *)(state + 0x250), size, step);
    vecNormalizeToLength_Metropolis(point, direction, size);
    point[2] = 0.0f;
    storeLoadedSumXYZ(point, point, (const float *)(moby + 0x10));
    point[2] += *(float *)(state + 0x70) + *(float *)(state + 0x74);
}
