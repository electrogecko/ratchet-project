// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_002930E4[];

unsigned char *vaPartType43SpawnColorStepChild_Metropolis(
    float scale, float step, void *owner, const float *position, int ticks, int mode,
    unsigned color, const float *velocity)
{
    unsigned char *part = vaAllocPart_Metropolis(0x43);

    if (part) {
        unsigned char *state = (unsigned char *)((unsigned)part + 32);

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        *(void **)(state + 12) = owner;
        *(float *)(state + 16) = scale;
        *(float *)(state + 20) = step;
        *(unsigned *)(part + 4) = color | 0x409B9B00;
        part[9] = 0x44;
        part[3] = 0x48;
        part[1] = 0;
        *(float *)(part + 12) = 52500.0f;
        part[8] = randomIntMod_Metropolis(255);
        *(short *)(state + 28) = mode;
        *(short *)(state + 24) = 0;
        if (mode == 0)
            part[2] = D_002930E4[0][0];
        else
            part[2] = D_002930E4[0][1];

        /* Only the first texture uses the lifetime-based color step. */
        if (mode == 0)
            *(short *)(state + 26) = (int)(127.0f / ticks);

        if (velocity) {
            *(float *)(state + 0) = velocity[0];
            *(float *)(state + 4) = velocity[1];
            *(float *)(state + 8) = velocity[2];
        }
        *(short *)(part + 10) = ticks;
    }
    return part;
}
