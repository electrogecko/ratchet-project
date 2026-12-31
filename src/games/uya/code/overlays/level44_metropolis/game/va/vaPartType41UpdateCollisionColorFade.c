// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern int vaCollLineFix_Metropolis(float *a, float *b, int mask, void *ignore, int flag);
extern unsigned packColorRgba8_Metropolis(float r, float g, float b, float a);
extern UyaQuadword D_0025BA20;

void vaPartType41UpdateCollisionColorFade_Metropolis(unsigned char *part)
{
    float step[4] __attribute__((aligned(16)));
    float *state;

    if (!part)
        return;

    state = (float *)(part + 32);
    state[7] += 0.0f;
    *(float *)(part + 12) += -100.0f;
    {
        UyaQuadword point, velocity;
        /* Keep the VU0 loads together after the scalar update. */
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3"
                 : "=j"(point), "=j"(velocity)
                 : "m"(*(UyaQuadword *)(part + 16)), "m"(*(UyaQuadword *)state),
                   "m"(*(float *)(part + 12)));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(velocity));
        storeVector(step, point);
    }

    if (state[0] != 0.0f || state[1] != 0.0f || state[2] != 0.0f) {
        if (vaCollLineFix_Metropolis((float *)(part + 16), step, 2, part, 0)) {
            *(UyaQuadword *)(part + 16) = D_0025BA20;
            clearQuadword(state);
            *(float *)(part + 12) += *(float *)(part + 12);
        } else {
            *(UyaQuadword *)(part + 16) = *(UyaQuadword *)step;
            if (state[3] != 0.0f)
                state[2] += state[3];
            else
                state[2] += -0.0063f;
        }
    }

    if (state[7] <= 0.0f || vaFastDecTimeShort_Metropolis((short *)(part + 10)) ||
        *(float *)(part + 12) < 0.0f ||
        step[0] < 0.01f || step[1] < 0.01f || step[2] < 0.01f) {
        vaDeletePart_Metropolis(part);
        return;
    }

    state[4] += -0.01f;
    if (state[4] < 0.0f)
        state[4] = 0.0f;
    state[5] += -0.03001f;
    if (state[5] < 0.0f)
        state[5] = 0.0f;
    state[6] += -0.05f;
    if (state[6] < 0.0f)
        state[6] = 0.0f;
    state[7] += 0.0f;
    if (state[7] < 0.0f)
        state[7] = 0.0f;
    *(unsigned *)(part + 4) = packColorRgba8_Metropolis(state[4], state[5], state[6], state[7]);
    part[8]--;
}
