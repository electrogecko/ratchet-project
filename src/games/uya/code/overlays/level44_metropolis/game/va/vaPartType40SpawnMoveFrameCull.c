// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern float randomFloatRange_Metropolis(float low, float high);
extern unsigned char *D_002930D8[];

unsigned char *vaPartType40SpawnMoveFrameCull_Metropolis(
    const float *position, const float *velocity, int ticks, unsigned color, int frame, int mode,
    float scale, float step, float decay)
{
    /* Preserve lifetime and step across allocation and the random draw. */
    register int savedTicks __asm__("$21") = ticks;
    register float savedStep __asm__("$f22") = step;
    unsigned char *part = vaAllocPart_Metropolis(0x40);

    if (part) {
        unsigned char *state = (unsigned char *)((unsigned)part + 32);

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        part[9] = 0x21;
        part[3] = mode ? 0x48 : 0x44;
        part[1] = 0;
        part[2] = D_002930D8[0][1];
        *(unsigned *)(part + 4) = color;
        *(float *)(part + 12) = scale * 210000.0f;
        part[8] = (int)randomFloatRange_Metropolis(0, 255.0f);
        *(short *)(part + 10) = savedTicks;
        *(UyaQuadword *)state = *(const UyaQuadword *)velocity;
        *(float *)(state + 16) = savedStep;
        *(float *)(state + 20) = decay;
        *(int *)(state + 24) = frame;
    }
    return part;
}
