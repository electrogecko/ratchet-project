#include "metropolis_particle.h"

extern void vecCopy4_Metropolis(float *out, float *src);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType17UpdateStagedAlphaVelocity_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    unsigned color;

    part[8] += state[8];
    advanceLoadedParticle((float *)(part + 16), (float *)(part + 16), (float *)(part + 48));
    if (*(float *)(part + 28) != 0.0f) {
        if (*(float *)(part + 28) == 2.0f)
            vecCopy4_Metropolis((float *)(part + 16), (float *)(part + 16));
        *(float *)(part + 28) = 2.0f;
    }
    *(float *)(part + 12) *= *(float *)(state + 12);

    if (!*(int *)(state + 4)) {
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            *(int *)(state + 4) = 1;
            *(short *)(part + 10) = 20;
            color = 0x7f000000 | *(unsigned *)state;
        } else {
            color = ((unsigned)((int)((10 - *(short *)(part + 10)) * 9.6f) + 32) << 24) | *(unsigned *)state;
        }
    } else if (*(int *)(state + 4) == 2) {
        float t;
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            vaDeletePart_Metropolis(part);
            return;
        }
        {
            float duration = state[11];
            t = (float)*(short *)(part + 10) / duration;
        }
        color = ((unsigned)(int)(state[10] * t + 0.0f) << 24) | (*(unsigned *)state & 0xffffff);
    } else if (*(int *)(state + 4) == 3) {
        float t;
        vaFastDecTimeShort_Metropolis((short *)(part + 10));
        t = (state[11] - *(short *)(part + 10)) / *(float *)(state + 28);
        if (t > 1.0f)
            t = 1.0f;
        *(unsigned *)(part + 4) = ((unsigned)(int)(state[10] * t + 0.0f) << 24) | (*(unsigned *)state & 0xffffff);

        /* Carry the unused lifetime into the fade-out phase. */
        if (state[11] - *(short *)(part + 10) >= (int)*(float *)(state + 28)) {
            state[11] -= (int)*(float *)(state + 28);
            *(int *)(state + 4) = 2;
        }
        return;
    } else {
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            vaDeletePart_Metropolis(part);
            return;
        }
        color = ((unsigned)(int)(*(short *)(part + 10) * 6.35f) << 24) | *(unsigned *)state;
    }

    *(unsigned *)(part + 4) = color;
}
