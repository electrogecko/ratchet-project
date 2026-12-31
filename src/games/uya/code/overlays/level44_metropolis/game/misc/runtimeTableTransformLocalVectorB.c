// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern float vecLength_Metropolis(const float *vector);
extern unsigned char *D_002486A4;

int runtimeTableTransformLocalVectorB_Metropolis(const float *position, int index)
{
    float temp[2][4] __attribute__((aligned(16)));
    if (index >= 0) {
        unsigned char *record = D_002486A4 + index * 128;
        subtractOffset(temp[0], position, (const float *)(record + 0x30));
        temp[0][3] = 0.0f;
        vecTransformByMatrix3_Metropolis(temp[1], temp[0], record + 0x40);
        if (vecLength_Metropolis(temp[1]) < 1.0f)
            return 1;
    }
    return 0;
}
