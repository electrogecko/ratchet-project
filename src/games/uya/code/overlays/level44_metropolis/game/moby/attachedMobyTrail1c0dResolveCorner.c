// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);

void attachedMobyTrail1c0dResolveCorner_Metropolis(const float *base, const void *matrix, float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    vecTransformByMatrix3_Metropolis(out, out, matrix);
    storeSumXYZ(out, out, base);
}
