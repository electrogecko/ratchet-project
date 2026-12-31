// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void effectMotionGetMovementAxisVector_Metropolis(void *unused, float *axis, int positive);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecCopy4_Metropolis(UyaQuadword *out, UyaQuadword *src);

void vaPartType2cUpdateFadeScaleLifetime_Metropolis(unsigned char *part)
{
    unsigned char *state;
    float *position;
    UyaQuadword point;
    float step[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float life;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    state = (unsigned char *)((unsigned)part + 32);
    position = (float *)(part + 16);
    life = (float)*(short *)(part + 10) / *(short *)(state + 28);
    *(unsigned *)(part + 4) = ((unsigned)(int)(*(short *)(state + 30) * life) << 24) |
                             (state[19] << 16) | (state[18] << 8) | state[17];

    step[3] = 0;
    step[0] = *(float *)(state + 0);
    step[1] = *(float *)(state + 4);
    step[2] = *(float *)(state + 8);
    /* The color input keeps the alpha write ahead of the position load. */
    __asm__ ("lqc2 %0,%1" : "=j"(point)
             : "m"(*(UyaQuadword *)position), "m"(*(unsigned *)(part + 4)));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(*(UyaQuadword *)step));
    *(UyaQuadword *)position = point;

    if (*(float *)(part + 28) != step[3]) {
        if (*(float *)(part + 28) == 2.0f)
            vecCopy4_Metropolis((UyaQuadword *)position, (UyaQuadword *)position);
        *(float *)(part + 28) = 2.0f;
    }

    effectMotionGetMovementAxisVector_Metropolis(position, axis, 0);
    vecScale_Metropolis(axis, axis, *(float *)(state + 12));
    addLoadedOffset(step, step, axis);
    vecScale_Metropolis(step, step, *(float *)(state + 24));
    *(float *)(state + 0) = step[0];
    *(float *)(state + 4) = step[1];
    *(float *)(state + 8) = step[2];
    part[8] += state[16];
    *(float *)(part + 12) += *(float *)(state + 20);
}
