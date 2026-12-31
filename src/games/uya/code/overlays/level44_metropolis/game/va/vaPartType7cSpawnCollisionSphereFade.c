// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_002931C8[];

unsigned char *vaPartType7cSpawnCollisionSphereFade_Metropolis(
    void *owner, const UyaQuadword *position, const UyaQuadword *velocity, int color,
    int duration, unsigned char flags, unsigned char step, unsigned char texture,
    float radius, float size, float endSize)
{
    unsigned char *part = vaAllocPart_Metropolis(0x7C);
    unsigned char *state;

    if (part) {
        part[9] = 0x44;
        part[3] = 0x48;
        part[1] = 0;
        part[8] = randomIntMod_Metropolis(256);
        *(float *)(part + 0xC) = size;
        part[2] = D_002931C8[0][texture];
        *(int *)(part + 4) = color;
        *(short *)(part + 0xA) = duration;
        *(UyaQuadword *)(part + 0x10) = *position;
        *(float *)(part + 0x1C) = 1.0f / duration;
        state = part + 0x20;
        *(void **)(state + 0x10) = owner;
        *(UyaQuadword *)state = *velocity;
        *(float *)(state + 0xC) = radius;
        *(float *)(state + 0x14) = size;
        *(float *)(state + 0x18) = endSize;
        state[0x1C] = color >> 24;
        state[0x1E] = flags;
        state[0x1D] = step;
    }
    return part;
}
