// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

static inline float absFloat(float x)
{
    __asm__ ("abs.s %0,%0" : "+f"(x));
    return x;
}

extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType2eUpdateRiseDampedFade_Metropolis(unsigned char *part)
{
    unsigned char *state = (unsigned char *)((unsigned)part + 0x20);
    float *height;
    float angle;
    UyaQuadword next = loadVector((float *)(part + 16));

    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(next) : "j"(loadVector((float *)state)));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 16)) : "j"(next) : "memory");

    *(float *)(part + 0xC) += 5880.0f;
    *(float *)(state + 0x14) *= 0.98f;
    angle = *(float *)(state + 0x10) + *(float *)(state + 0x14);
    *(float *)(state + 0x10) = angle;
    part[8] = (int)angle;

    height = *(float **)(state + 0x18);
    if (height && absFloat(*(float *)(part + 0x18) - *height) < 0.2f)
        *(float *)(part + 0x18) = *height + 0.02f;

    if (--*(short *)(part + 0xA) == 0) {
        *(unsigned *)(part + 4) -= 0x01000000;
        *(short *)(part + 0xA) = 1;
    }
    if (!(*(unsigned *)(part + 4) & 0xFF000000))
        vaDeletePart_Metropolis(part);
}
