// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern float randomSignedFloatRange_Metropolis(float low, float high);
extern int randomIntMod_Metropolis(int limit);
extern float randomFloatRange_Metropolis(float low, float high);
extern unsigned char *D_0029300C[];

unsigned char *vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(
    const UyaQuadword *position, int step, unsigned color,
    float range, float low, float high, float rate, float size)
{
    unsigned char *part = vaAllocPart_Metropolis(13);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 16) = *position;
        *(unsigned *)(part + 4) = color;
        part[9] = 68;
        part[3] = 72;
        part[1] = 0;
        *(float *)(part + 12) = size;
        part[8] = 0;
        part[2] = D_0029300C[0][0];

        *(float *)(part + 16) += randomSignedFloatRange_Metropolis(0.0f, range);
        *(float *)(part + 20) += randomSignedFloatRange_Metropolis(0.0f, range);
        *(float *)(part + 24) += randomSignedFloatRange_Metropolis(0.0f, range);
        *(short *)(part + 10) = 10;

        state = part + 32;
        *(int *)(state + 4) = 0;
        /* Unsigned subtraction retains the EE wrap for the most negative step. */
        if (randomIntMod_Metropolis(2))
            *(int *)(state + 8) = step;
        else
            *(int *)(state + 8) = (int)(0u - (unsigned)step);
        *(unsigned *)(state + 20) = color & 0xffffff;
        *(float *)(state + 12) = randomFloatRange_Metropolis(low, high);
        *(float *)(state + 16) = rate;
    }
    return part;
}
