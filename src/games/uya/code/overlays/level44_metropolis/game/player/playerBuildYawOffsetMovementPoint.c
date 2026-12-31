// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);

void playerBuildYawOffsetMovementPoint_Metropolis(const unsigned char *player, float *out, int translate, float radius, float yaw, float height)
{
    out[0] = vaFastCosf_Metropolis(yaw) * radius;
    out[1] = vaFastSinf_Metropolis(yaw) * radius;
    out[2] = height;
    vecTransformByMatrix4_Metropolis(out, out, player + 0x20);
    if (translate)
        addTranslation(out, player + 0xA0);
}
