// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int func_0019D650(void);
extern unsigned char *D_00292FE8[];

unsigned char *vaPartType04Spawn_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, unsigned color, unsigned endColor,
    int duration, int baseSize, int sizeDelta, int blend)
{
    unsigned char *part = vaAllocPart_Metropolis(4);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        part[9] = 0xA4;
        *(unsigned *)(part + 4) = color;
        part[3] = blend ? 0x48 : 0x44;
        part[1] = 0;
        part[2] = D_00292FE8[0][0];
        part[8] = func_0019D650();
        *(float *)(part + 0xC) = 0.0f;
        state = part + 0x20;
        *(UyaQuadword *)(part + 0x10) = *position;
        *(UyaQuadword *)state = *velocity;
        *(short *)(part + 0xA) = duration;
        *(int *)(state + 0x1C) = duration;
        *(unsigned *)(state + 0x10) = color;
        *(unsigned *)(state + 0x14) = endColor;
        *(short *)(state + 0x18) = sizeDelta;
        *(short *)(state + 0x1A) = baseSize;
    }
    return part;
}
