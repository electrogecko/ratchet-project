// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out);
extern void mobyBuildJointWorldMatrix_Metropolis(void *moby, int joint, float *matrix);

typedef struct {
    unsigned char *moby;
    float startSize;
    float endSize;
    short fadeTime;
    short duration;
    float offset;
    unsigned char joint;
    unsigned char reserved;
    unsigned char alpha;
    unsigned char axis;
} JointScale;

/* The EE conversion reuses the divisor register after division. */
static inline int roundParticleFraction(float input, float divisor)
{
    int result;

    __asm__ ("div.s %0,%0,%1\n\tcvt.w.s %1,%0" : "+f"(input), "+f"(divisor));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(divisor));
    return result;
}

void func_00499420(unsigned char *part)
{
    JointScale *state = (JointScale *)(part + 0x20);
    float matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float fraction;
    short life;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)) ||
        !state->moby || state->moby[0x20] == 0xFE || state->moby[0x20] == 0xFD) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (state->offset != 0.0f) {
        mobyBuildJointWorldMatrix_Metropolis(state->moby, state->joint, matrix);
        vecNormalizeToLength_Metropolis(offset, matrix + state->axis * 4, state->offset);
        storeSumXYZ((float *)(part + 0x10), matrix + 12, offset);
    } else {
        mobyGetJointWorldPosition_Metropolis(state->moby, state->joint, (float *)(part + 0x10));
    }

    life = *(short *)(part + 0xA);
    fraction = (float)life / state->duration;
    *(float *)(part + 0xC) = state->endSize + (state->startSize - state->endSize) * fraction;
    if (life < state->fadeTime) {
        unsigned int alpha = roundParticleFraction(state->alpha * (float)life, state->fadeTime);
        *(unsigned int *)(part + 4) = (*(unsigned int *)(part + 4) & 0xFFFFFF) | (alpha << 24);
    }
}
