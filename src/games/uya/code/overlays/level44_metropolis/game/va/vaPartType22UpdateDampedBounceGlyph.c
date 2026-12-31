// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern int randomIntMod_Metropolis(int range);
extern float vecLength3_Metropolis(const float *v);
extern void vecNormalize3ToLength_Metropolis(float *out, const float *v, float length);
extern void dampFloatTowardTarget_Metropolis(float *value, float target, float step);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float D_00249FD8[];

void vaPartType22UpdateDampedBounceGlyph_Metropolis(unsigned char *part)
{
    float *state = (float *)(part + 32);
    float motion[4] __attribute__((aligned(16)));
    float angle, offset;
    int ticks;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    if (*(float *)(part + 24) > state[4]) {
        state[2] = 0.0f;
        if (*(short *)(part + 10) > 12)
            *(short *)(part + 10) = 12;
    }
    if (*(float *)(part + 24) + 0.866666675f > state[4] &&
        randomIntMod_Metropolis(20) == 0 && *(short *)(part + 10) > 12)
        *(short *)(part + 10) = 12;

    ticks = *(short *)(part + 10);
    if (ticks < 14) {
        unsigned color = *(unsigned *)(part + 4);
        int alpha = (int)(color >> 24) * ticks / 14;
        *(unsigned *)(part + 4) = ((unsigned)alpha << 24) | (color & 0xFFFFFF);
    }
    *(float *)(part + 12) += 840.000061f;
    if (*(float *)(part + 12) > state[3])
        *(float *)(part + 12) = state[3];

    /* Only XYZ is initialized. Both position adds preserve the existing W. */
    motion[0] = state[0];
    motion[1] = state[1];
    motion[2] = state[2];
    vecNormalize3ToLength_Metropolis(motion, motion, vecLength3_Metropolis(motion) * 0.97f);
    storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), motion);
    dampFloatTowardTarget_Metropolis(motion + 2, 0.0216666665f, 0.00138888892f);
    state[1] = motion[1];
    state[0] = motion[0];
    state[2] = motion[2];

    state[5] = angleAddWrapPi_Metropolis(state[5], state[6]);
    angle = angleAddWrapPi_Metropolis(D_00249FD8[0], 1.57079637f);
    offset = vaFastSinf_Metropolis(state[5]) * state[7];
    motion[0] = vaFastCosf_Metropolis(angle) * offset;
    motion[1] = vaFastSinf_Metropolis(angle) * offset;
    motion[2] = 0;
    storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), motion);
}
