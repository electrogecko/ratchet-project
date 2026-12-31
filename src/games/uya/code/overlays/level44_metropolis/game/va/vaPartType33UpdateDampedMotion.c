// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecScaleInPlace_Metropolis(float *unused, float *src, float scale);

void func_00491C50(unsigned char *part)
{
    float temp[4] __attribute__((aligned(16)));
    float *velocity = (float *)(part + 32);
    float *position = (float *)(part + 16);
    unsigned int color;
    float size;

    vecScaleInPlace_Metropolis(temp, velocity, 0.95f);
    velocity[2] += 1.0f / 720.0f;
    {
        UyaQuadword point = *(UyaQuadword *)position;
        UyaQuadword step = *(UyaQuadword *)velocity;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(step));
        storeParticleVector(position, point);
        storeParticleVector(temp, point);
    }
    color = *(unsigned int *)(part + 4) - 0x02000000;
    *(unsigned int *)(part + 4) = color;
    /* Only alpha values 1 through 95 reach the timer after the subtraction. */
    if ((color & 0xff000000) - 1 > 0x5effffff ||
        vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    size = *(float *)(part + 12);
    part[8]++;
    *(float *)(part + 12) = size + (210000.0f - size) * 0.07f;
}
