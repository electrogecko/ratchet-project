// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern float randomFloatRange_Metropolis(float min, float max);
extern unsigned char *D_00293064[];

unsigned char *vaPartType23SpawnGroundProbeFade_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, int mode, int value)
{
    unsigned char *part = vaAllocPart_Metropolis(0x23);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        *(unsigned *)(part + 4) = 0x80808080;
        part[9] = 0x12;
        part[3] = 0x44;
        part[1] = 0;
        state = part + 0x20;
        *(float *)(part + 0xC) = randomFloatRange_Metropolis(10500.0f, 16800.0f);
        part[2] = D_00293064[0][0];
        *(UyaQuadword *)state = *velocity;
        *(int *)(state + 0x10) = mode;
        *(int *)(state + 0x14) = value;
        *(float *)(state + 0x18) = *(float *)(part + 0x18);
        if (mode == 2)
            *(float *)(state + 0x18) = 0.0f;
        *(float *)(state + 0x1C) = randomFloatRange_Metropolis(0.00291666668f, 0.005f);
    }
    return part;
}
