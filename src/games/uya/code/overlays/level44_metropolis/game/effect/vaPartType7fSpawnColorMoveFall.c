// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_002931D4[];

unsigned char *vaPartType7fSpawnColorMoveFall_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, int duration, int step,
    unsigned color, unsigned endColor, int texture, float size, float endSize, float gravity)
{
    unsigned char *part = vaAllocPart_Metropolis(0x7F);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        part[9] = 0x44;
        part[3] = 0x48;
        part[1] = 0;
        *(float *)(part + 0xC) = size;
        part[8] = randomIntMod_Metropolis(255);
        part[2] = D_002931D4[0][texture];
        *(short *)(part + 0xA) = duration;
        state = part + 0x20;
        *(UyaQuadword *)state = *velocity;
        *(float *)(state + 0xC) = 1.0f / *(short *)(part + 0xA);
        *(float *)(state + 0x10) = (endSize - size) / duration;
        *(unsigned *)(state + 0x18) = color;
        *(unsigned *)(state + 0x1C) = endColor;
        *(short *)(state + 0x16) = (int)(gravity * 128.0f);
        state[0x14] = step;
    }
    return part;
}
