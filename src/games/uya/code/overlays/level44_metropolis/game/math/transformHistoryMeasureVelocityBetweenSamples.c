// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern float D_0024130C;
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void transformHistoryMeasureVelocityBetweenSamples_Metropolis(
    float *out, const float *start, const float *end, const int *first, const int *last)
{
    /* Retail performs both divisions without checking for a zero interval. */
    float elapsed = (*last - *first) / (D_0024130C * 1000.0f);

    storeLoadedDifferenceXYZ(out, end, start);
    vecScale_Metropolis(out, out, 1.0f / elapsed);
}
