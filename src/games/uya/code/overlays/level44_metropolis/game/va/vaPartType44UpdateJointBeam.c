// shelf-compile-profile: g8_opt_stack_vu0_fpu2_eeas_loop6_g0

#include "metropolis_particle.h"

extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float randomFloatRange_Metropolis(float low, float high);
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *position);
extern void mobyBuildJointWorldMatrix_Metropolis(void *moby, int joint, float *matrix);

typedef struct {
    unsigned char *moby;
    unsigned char joint;
    unsigned char variation;
    short oClass;
    float width;
    float length;
} JointParticle;

void func_00493B70(unsigned char *part)
{
    JointParticle *state = (JointParticle *)(part + 0x30);
    float matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float width, endWidth, variation, scale;

    if (!state->moby || *(short *)(state->moby + 0xAA) != state->oClass ||
        state->moby[0x20] == 0xFE || state->moby[0x20] == 0xFD) {
        vaDeletePart_Metropolis(part);
        return;
    }
    width = state->width * randomFloatRange_Metropolis(0.05f, 1.0f);
    endWidth = *(float *)(part + 0x2C);
    mobyGetJointWorldPosition_Metropolis(state->moby, state->joint, (float *)(part + 0x10));
    mobyBuildJointWorldMatrix_Metropolis(state->moby, state->joint, matrix);
    variation = state->variation;
    scale = randomFloatRange_Metropolis(-variation, variation);
    variation = scale / 100.0f;
    variation -= 1.0f;
    vecNormalizeToLength_Metropolis(offset, matrix, variation * state->length);
    advanceLoadedParticle((float *)(part + 0x20), (float *)(part + 0x10), offset);
    *(float *)(part + 0x1C) = width;
    *(float *)(part + 0x2C) = endWidth;
}
