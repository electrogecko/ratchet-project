// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern float randomFloatRange_Metropolis(float low, float high);
extern unsigned char *D_0029318C[];

unsigned char *vaPartType6dSpawnDampedDrift_Metropolis(
    const float *position, const float *velocity, int flags, float scale)
{
    /* Keep the draw flags live across allocation in the saved register. */
    register int drawFlags __asm__("$16") = flags;
    unsigned char *part = vaAllocPart_Metropolis(0x6D);

    if (part) {
        unsigned char *state = (unsigned char *)((unsigned)part + 32);
        unsigned color;

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        part[9] = 0x44;
        part[3] = drawFlags;
        part[1] = 0;
        part[8] = randomIntMod_Metropolis(255);
        *(short *)(part + 10) = randomIntRangeInclusive_Metropolis(5, 50);
        *(UyaQuadword *)state = *(const UyaQuadword *)velocity;
        *(float *)(part + 12) = scale * 210000.0f * 2.5f;
        *(int *)(state + 16) = randomIntRangeInclusive_Metropolis(64, 128);
        part[2] = D_0029318C[0][0];

        color = vaColorLerpFunc_Metropolis(0x103080, 0, randomFloatRange_Metropolis(0, 0.5f));
        *(unsigned *)(part + 4) = color | (*(unsigned *)(state + 16) << 24);
    }
    return part;
}
