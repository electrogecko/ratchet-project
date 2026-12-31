// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);

void effectMotionLocalOffsetToWorld_Metropolis(const unsigned char *moby, float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    vecTransformByMatrix3_Metropolis(out, out, moby + 0xC0);
    storeSumXYZ(out, out, (const float *)(moby + 0x10));
}
