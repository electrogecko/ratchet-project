// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern unsigned char *D_002930AC[];

unsigned char *vaPartType3cSpawnCollisionColorFade_Metropolis(
    const float *position, const float *velocity, unsigned color, int ticks,
    unsigned char rotation, int follow, int flags, unsigned char *owner, float scale)
{
    unsigned char *part = vaAllocPart_Metropolis(0x3C);

    if (part) {
        float *state = (float *)((unsigned)part + 32);

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        state[0] = velocity[0];
        state[1] = velocity[1];
        state[2] = velocity[2];
        *(unsigned char **)(state + 3) = owner;
        *(int *)(state + 7) = follow;
        if (follow == 1) {
            float base[4] __attribute__((aligned(16)));

            /* With no owner, follow mode uses the world origin. */
            clearQuadword(base);
            if (*(unsigned char **)(state + 3))
                *(UyaQuadword *)base = *(UyaQuadword *)(*(unsigned char **)(state + 3) + 16);
            state[4] = *(float *)(part + 16) - base[0];
            state[5] = *(float *)(part + 20) - base[1];
            state[6] = *(float *)(part + 24) - base[2];
        }

        *(unsigned *)(part + 4) = color;
        part[9] = ((unsigned)(flags >> 5) << 4) + 1;
        part[3] = 0x48;
        *(float *)(part + 12) = scale * 210000.0f;
        part[8] = rotation;
        part[1] = 0;
        part[2] = D_002930AC[0][0];
        *(short *)(part + 10) = ticks;
    }
    return part;
}
