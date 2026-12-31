// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern float randomFloatRange_Metropolis(float min, float max);
extern unsigned char *D_00293090[];

unsigned char *vaPartType2eSpawnRiseDampedFade_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity,
    float *height, float size, float spin)
{
    unsigned char *part = vaAllocPart_Metropolis(0x2E);
    unsigned char *state;
    float angle;

    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        state = part + 0x20;
        *(unsigned *)(part + 4) = ((unsigned)(randomIntMod_Metropolis(10) + 38) << 24) | 0x808080;
        part[9] = 0x21;
        part[3] = 0x48;
        part[1] = 1;
        part[2] = D_00293090[0][0];
        *(short *)(part + 0xA) = 5;
        *(float *)(part + 0xC) = size * 210000.0f;
        *(UyaQuadword *)state = *velocity;
        angle = randomFloatRange_Metropolis(0.0f, 256.0f);
        *(float *)(state + 0x10) = angle;
        part[8] = (int)angle;
        *(float *)(state + 0x14) = spin;
        *(float **)(state + 0x18) = height;
    }
    return part;
}
