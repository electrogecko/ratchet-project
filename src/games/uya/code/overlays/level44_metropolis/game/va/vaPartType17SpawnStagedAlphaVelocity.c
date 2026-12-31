// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern float randomSignedFloatRange_Metropolis(float low, float high);
extern int randomIntMod_Metropolis(int limit);
extern float randomFloatRange_Metropolis(float low, float high);
extern unsigned char *D_00293034[];

unsigned char *vaPartType17SpawnStagedAlphaVelocity_Metropolis(
    const UyaQuadword *position, int step, const UyaQuadword *velocity, unsigned color, int frame,
    float range, float low, float high, float size)
{
    unsigned char *part = vaAllocPart_Metropolis(23);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 16) = *position;
        *(unsigned *)(part + 4) = color | 0x20000000;
        part[9] = 116;
        part[3] = 72;
        part[1] = 0;
        *(float *)(part + 12) = size;
        part[8] = 0;
        part[2] = D_00293034[0][0];

        *(float *)(part + 16) += randomSignedFloatRange_Metropolis(0.0f, range);
        *(float *)(part + 20) += randomSignedFloatRange_Metropolis(0.0f, range);
        *(float *)(part + 24) += randomSignedFloatRange_Metropolis(0.0f, range);
        *(float *)(part + 28) = frame;
        *(short *)(part + 10) = 10;

        state = part + 32;
        *(int *)(state + 4) = 0;
        *(unsigned *)(part + 32) = color;
        /* Unsigned subtraction retains the EE wrap for the most negative step. */
        if (randomIntMod_Metropolis(2))
            *(short *)(state + 8) = step;
        else
            *(short *)(state + 8) = (int)(0u - (unsigned)step);
        *(float *)(state + 12) = randomFloatRange_Metropolis(low, high);

        /* The fourth velocity lane is overwritten with 30 after the copy. */
        *(UyaQuadword *)(state + 16) = *velocity;
        *(float *)(state + 28) = 30.0f;
    }
    return part;
}
