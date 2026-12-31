// shelf-compile-profile: g8_opt_stack_noczd_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_0029315C[];

extern void vaPartType61UpdateAlphaMoveWorldOffset_Metropolis(unsigned char *part);

unsigned char *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
    const UyaQuadword *position, const float *velocity, int duration, unsigned color,
    int step, int alpha, int endAlpha, int texture, float size, float endSize, float gravity)
{
    unsigned char *part = vaAllocPart_Metropolis(0x61);
    unsigned char *state;

    if (part) {
        *(UyaQuadword *)(part + 0x10) = *position;
        part[9] = 0x44;
        part[3] = 0x48;
        part[1] = 0;
        *(float *)(part + 0xC) = size;
        *(unsigned *)(part + 4) = ((unsigned)alpha << 24) | color;
        part[8] = randomIntMod_Metropolis(255);
        part[2] = D_0029315C[0][texture];
        *(short *)(part + 0xA) = duration;
        state = part + 0x20;
        *(float *)(state + 0) = velocity[0];
        *(float *)(state + 4) = velocity[1];
        *(float *)(state + 8) = velocity[2];
        *(float *)(state + 0xC) = gravity;
        state[0x14] = (endAlpha - alpha) / duration;
        state[0x15] = step;
        *(float *)(state + 0x10) = (endSize - size) / duration;
        *(void (**)(unsigned char *))(state + 0x1C) = vaPartType61UpdateAlphaMoveWorldOffset_Metropolis;
    }
    return part;
}
