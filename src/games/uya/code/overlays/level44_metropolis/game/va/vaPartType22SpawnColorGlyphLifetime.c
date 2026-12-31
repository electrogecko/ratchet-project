// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern float randomFloatRange_Metropolis(float low, float high);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern float mobyProjectGroundAlignedVector_Metropolis(const float *point, float *normal);
extern float randomAngleRadians_Metropolis(void);
extern unsigned char *D_00293060[];

unsigned char *vaPartType22SpawnColorGlyphLifetime_Metropolis(
    const float *position, const float *velocity, unsigned color, float scale, float height)
{
    unsigned char *part = vaAllocPart_Metropolis(0x22);

    if (part) {
        float *state = (float *)((unsigned)part + 32);

        *(unsigned *)(part + 4) = color;
        part[1] = 0;
        part[9] = 0x44;
        part[3] = 0x44;
        state[3] = randomFloatRange_Metropolis(0.75f, 1.25f) * scale;
        *(float *)(part + 12) = 5250.0f;
        part[8] = randomIntRangeInclusive_Metropolis(-10, 10) - 128;
        part[2] = D_00293060[0][0];
        *(short *)(part + 10) = randomIntRangeInclusive_Metropolis(70, 140);

        if (height == -1.0f)
            state[4] = mobyProjectGroundAlignedVector_Metropolis(position, 0);
        else
            state[4] = height;
        state[5] = randomAngleRadians_Metropolis();
        state[6] = randomFloatRange_Metropolis(0.029088823f, 0.116355292f);
        state[7] = randomFloatRange_Metropolis(0.008333334f, 0.023333333f);
        state[0] = velocity[0];
        state[1] = velocity[1];
        state[2] = velocity[2];
        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
    }
    return part;
}
