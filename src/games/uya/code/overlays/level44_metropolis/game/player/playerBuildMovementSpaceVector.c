// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);

void playerBuildMovementSpaceVector_Metropolis(const unsigned char *player, float *out, int translate, float x, float y, float z)
{
    clearQuadword(out);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    vecTransformByMatrix4_Metropolis(out, out, player + 0x20);
    if (translate)
        addTranslation(out, player + 0xA0);
}
