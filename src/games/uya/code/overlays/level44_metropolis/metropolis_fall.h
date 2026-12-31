#ifndef UYA_METROPOLIS_FALL_H
#define UYA_METROPOLIS_FALL_H

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecCopy4_Metropolis(float *dst, const float *src);
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int start, unsigned int end);

typedef struct {
    float velocity[4]; /* xyz motion and gravity in w */
    float rate;
    float floor;
    int reserved;
    unsigned char phase;
} FallState;

static inline void updateFallingParticle(unsigned char *part, unsigned int start, unsigned int end)
{
    FallState *state = (FallState *)(part + 0x20);
    float *position = (float *)(part + 0x10);

    vecCopy4_Metropolis(position, position);
    if (state->phase == 0) {
        *(unsigned int *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(short *)(part + 0xA) * state->rate, start, end);
    } else if (state->phase == 1) {
        if (*(float *)(part + 0x18) > state->floor) {
            addOffset(position, position, state->velocity);
            state->velocity[2] -= state->velocity[3];
        }
    } else if (state->phase == 2) {
        *(unsigned int *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(short *)(part + 0xA) * state->rate, 0x00232323, 0x7F232323);
    }

    /* Retail decrements before each phase test. */
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)) && state->phase == 0) {
        state->phase = 1;
        *(short *)(part + 0xA) = 300;
    } else if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)) && state->phase == 1) {
        state->phase = 2;
        *(short *)(part + 0xA) = 150;
        state->rate = 1.0f / 150.0f;
    } else if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)) && state->phase == 2) {
        vaDeletePart_Metropolis(part);
    }
}

#endif
