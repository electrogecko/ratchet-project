// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned vaColorLerpFunc_Metropolis(unsigned from, unsigned to, float t);

void vaPartType3cUpdateCollisionColorFade_Metropolis(unsigned char *part)
{
    float step[4] __attribute__((aligned(16)));
    float *state = (float *)((unsigned)part + 32);

    step[3] = 0;
    step[0] = state[0];
    step[1] = state[1];
    step[2] = state[2];
    if (*(int *)(state + 7) == 1) {
        float base[4] __attribute__((aligned(16)));
        unsigned char *owner = *(unsigned char **)(state + 3);

        /* As in the constructor, a missing owner means the world origin. */
        clearQuadword(base);
        if (owner)
            *(UyaQuadword *)base = *(UyaQuadword *)(owner + 16);
        *(float *)(part + 16) = base[0] + state[4];
        *(float *)(part + 20) = base[1] + state[5];
        *(float *)(part + 24) = base[2] + state[6];
        addLoadedOffset((float *)(part + 16), (float *)(part + 16), step);
        state[4] = *(float *)(part + 16) - base[0];
        state[5] = *(float *)(part + 20) - base[1];
        state[6] = *(float *)(part + 24) - base[2];
    } else {
        addLoadedOffset((float *)(part + 16), (float *)(part + 16), step);
    }

    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f ||
        vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    if (*(short *)(part + 10) < 300)
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(unsigned *)(part + 4) & 0xFFFFFF, *(unsigned *)(part + 4),
            (float)(*(short *)(part + 10) - 1) / *(short *)(part + 10));
}
