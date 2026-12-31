// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

static inline void advanceEndpoint(float *position, const float *velocity)
{
    UyaQuadword pos, delta;
    __asm__ ("lqc2 %1,%3\n\tlqc2 %0,%2\n\tvadd.xyz %0,%0,%1"
             : "=&j"(pos), "=&j"(delta)
             : "m"(*(const UyaQuadword *)position), "m"(*(const UyaQuadword *)velocity)
             : "memory");
    storeParticleVector(position, pos);
}

extern void vecCopy4_Metropolis(float *dst, const float *src);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType13UpdateRotatingAlphaDecay_Metropolis(unsigned char *part)
{
    float *start = (float *)(part + 0x10);
    float *end = (float *)(part + 0x20);
    float *velocity = (float *)(part + 0x30);
    unsigned int color;

    advanceEndpoint(start, velocity);
    advanceEndpoint(end, velocity);

    vecCopy4_Metropolis(start, start);
    vecCopy4_Metropolis(end, end);
    color = *(unsigned int *)(part + 4) - ((unsigned int)(int)velocity[3] << 24);
    *(unsigned int *)(part + 4) = color;
    *(unsigned int *)(part + 0xC) = color;
    if ((int)color < 0)
        vaDeletePart_Metropolis(part);
}
