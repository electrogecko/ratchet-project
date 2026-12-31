// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);
extern float D_242508[4];
extern void vecLerp3_Metropolis(float *out, const float *start, const float *end, float amount);

void cameraApplyDistanceSpringRequest_Metropolis(unsigned char *camera)
{
    unsigned char *state = *(unsigned char **)(camera + 0x70);
    unsigned char *spring = state + 0x210;
    float *offset = (float *)(state + 0x180);
    float delta[4] __attribute__((aligned(16)));
    float distance;

    if (*(short *)(state + 0x10) > 0) {
        storeLoadedDifferenceXYZ(delta, (float *)state, (float *)(state + 0xB0));
        vecLerp3_Metropolis(offset, offset, delta, D_242508[*(int *)(camera + 0x94)]);
        distance = vecLength_Metropolis(offset);
        if (distance > offset[11]) {
            distance = offset[11];
            vecNormalizeToLength_Metropolis(offset, offset, distance);
        } else if (distance < offset[11] - *(float *)(spring + 0x30)) {
            distance = offset[11] - *(float *)(spring + 0x30);
            vecNormalizeToLength_Metropolis(offset, offset, distance);
        }
        *(float *)(spring + 0x30) = offset[11] - distance;
    }
}
