// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int vaCollLineFix_Metropolis(float *start, float *end, int mask, void *ignore, int flags);
extern float D_00249FC0[4];
extern int func_00452238(float *out, const float *src, float maxLength);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);

int soundBuildSourceVectorFromListener_Metropolis(const unsigned char *source, float *point, float *listener)
{
    float end[4] __attribute__((aligned(16)));

    if (!listener)
        listener = D_00249FC0;
    storeLoadedDifferenceXYZ(end, (const float *)(source + 32), listener);
    vecScale_Metropolis(end, end, 0.75f);
    func_00452238(end, end, 64.0f);
    storeLoadedSumXYZ(end, end, listener);
    if (vecDistanceSquared_Metropolis(point, end) > 900.0f)
        return 0;
    return vaCollLineFix_Metropolis(point, end, 130, *(void *const *)(source + 28), 0);
}
