// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern unsigned packColorRgba8_Metropolis(float r, float g, float b, float a);
extern float randomFloatRange_Metropolis(float low, float high);
extern unsigned char *D_0029303C[];

void vaPartType19SpawnCollisionColorFade_Metropolis(
    const float *position, const float *velocity, int mode, float scale, float speed)
{
    unsigned char *part = vaAllocPart_Metropolis(0x19);

    if (part) {
        float *state = (float *)((unsigned)part + 32);

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        if (!mode) {
            *(unsigned *)(part + 4) = packColorRgba8_Metropolis(1.0f, 1.0f, 1.0f, 0.6f);
            state[6] = state[5] = state[4] = 1.0f;
        } else {
            *(unsigned *)(part + 4) = packColorRgba8_Metropolis(1.0f, 1.0f, 1.0f, 0.6f);
            state[6] = state[5] = state[4] = -1.0f;
        }

        part[9] = 0x44;
        part[3] = 0x48;
        part[1] = 0;
        if (scale < 0)
            *(float *)(part + 12) = randomFloatRange_Metropolis(5000.0f, 30000.0f);
        else
            *(float *)(part + 12) = scale;
        part[8] = 0;
        part[2] = D_0029303C[0][0];
        state[7] = 0.6f;
        *(short *)(part + 10) = 80;
        *(UyaQuadword *)state = *(const UyaQuadword *)velocity;
        state[3] = speed;
    }
}
