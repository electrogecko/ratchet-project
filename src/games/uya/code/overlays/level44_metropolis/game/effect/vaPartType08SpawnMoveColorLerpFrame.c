// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern unsigned char *D_00292FF8[];

void vaPartType08SpawnMoveColorLerpFrame_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity,
    unsigned color, unsigned endColor, int duration, float size)
{
    unsigned char *part;
    unsigned char *state;

    if (!duration)
        return;
    part = vaAllocPart_Metropolis(8);
    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        part[9] = 0xA4;
        part[3] = 0x48;
        *(unsigned *)(part + 4) = color;
        part[1] = 0;
        *(float *)(part + 0xC) = 0.0f;
        part[8] = 0;
        part[2] = D_00292FF8[0][0];
        state = part + 0x20;
        *(UyaQuadword *)state = *velocity;
        *(short *)(part + 0xA) = duration;
        *(float *)(state + 0x1C) = size / duration;
        *(unsigned *)(state + 0x10) = color;
        *(int *)(state + 0x18) = duration;
        *(unsigned *)(state + 0x14) = endColor;
    }
}
