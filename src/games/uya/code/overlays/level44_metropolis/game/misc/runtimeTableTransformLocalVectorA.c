// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern float vecLength3_Metropolis(const float *v);
extern unsigned char *D_002486AC;

int runtimeTableTransformLocalVectorA_Metropolis(const float *point, int index)
{
    unsigned char *entry;
    float delta[4] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));

    if (index < 0)
        return 0;
    entry = D_002486AC + index * 0x80;
    subtractOffset(delta, point, (const float *)(entry + 0x30));
    delta[3] = 0.0f;
    vecTransformByMatrix3_Metropolis(local, delta, entry + 0x40);
    if (vecLength3_Metropolis(local) < 1.0f && local[2] >= -1.0f && local[2] <= 1.0f)
        return 1;
    return 0;
}
