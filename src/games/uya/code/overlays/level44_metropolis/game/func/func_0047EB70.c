// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);

void func_0047EB70(const unsigned char *moby, float *out, float x, float y, float z)
{
    float offset[4] __attribute__((aligned(16)));

    offset[0] = x;
    offset[1] = y;
    offset[2] = z;
    vecTransformByMatrix3_Metropolis(offset, offset, moby + 0xC0);
    addOffset(out, out, offset);
}
