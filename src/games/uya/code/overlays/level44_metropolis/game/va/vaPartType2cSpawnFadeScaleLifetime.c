// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_00293088[];

unsigned char *vaPartType2cSpawnFadeScaleLifetime_Metropolis(
    const UyaQuadword *position, const float *velocity, int duration, int alpha,
    int color, int step, float size, float scaleA, float scaleB, float gravity, float initialW)
{
    unsigned char *part = vaAllocPart_Metropolis(0x2c);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 16) = *position;
        *(float *)(part + 12) = size;
        *(float *)(part + 28) = initialW;
        part[1] = 0;
        /* Keep any high bits already present in the incoming color. */
        *(unsigned int *)(part + 4) = ((unsigned int)alpha << 24) | color;
        part[9] = 0x44;
        part[3] = 0x48;
        part[8] = randomIntMod_Metropolis(255);
        part[2] = D_00293088[0][0];
        *(short *)(part + 10) = duration;

        state = part + 32;
        *(float *)(state + 0) = velocity[0];
        *(float *)(state + 4) = velocity[1];
        *(float *)(state + 8) = velocity[2];
        state[16] = step;
        *(float *)(state + 20) = scaleA;
        *(float *)(state + 24) = scaleB;
        state[17] = color;
        state[18] = color >> 8;
        state[19] = color >> 16;
        *(short *)(state + 28) = duration;
        *(short *)(state + 30) = alpha;
        *(float *)(state + 12) = gravity;
    }
    return part;
}
