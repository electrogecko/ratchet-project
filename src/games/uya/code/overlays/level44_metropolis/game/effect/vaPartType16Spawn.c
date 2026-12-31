// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int func_0019D650(void);
extern unsigned char *D_00293030[];

void vaPartType16Spawn_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity,
    unsigned color, unsigned endColor, int duration, float size)
{
    unsigned char *part = vaAllocPart_Metropolis(0x16);
    unsigned char *state;

    if (part) {
        *(unsigned *)(part + 4) = color;
        part[1] = 0;
        part[9] = 0x74;
        part[3] = 0x44;
        *(float *)(part + 0xC) = size * 0.2f;
        part[8] = func_0019D650();
        state = part + 0x20;
        part[2] = D_00293030[0][0];
        *(short *)(part + 0xA) = duration;
        *(short *)(state + 0x18) = duration;
        *(float *)(state + 0x1C) = (size - *(float *)(part + 0xC)) / (float)duration;
        *(unsigned *)(state + 0x10) = color;
        *(unsigned *)(state + 0x14) = endColor;
        *(UyaQuadword *)state = *velocity;
        *(UyaQuadword *)(part + 0x10) = *position;
        *(float *)(state + 0xC) = 0.000344444445f;
    }
}
