// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

static inline void advancePosition(float *position, const float *velocity)
{
    UyaQuadword pos, delta;
    __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1"
             : "=&j"(pos), "=&j"(delta)
             : "m"(*(const UyaQuadword *)position), "m"(*(const UyaQuadword *)velocity)
             : "memory");
    storeParticleVector(position, pos);
}

extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType39UpdateRiseAlphaLifetime_Metropolis(unsigned char *part)
{
    float *state = (float *)(part + 32);
    int ticks;

    advancePosition((float *)(part + 16), state);
    *(float *)(part + 12) += 5880.0f;
    state[5] *= 0.98f;
    state[4] += state[5];
    part[8] = (int)state[4];
    if (--*(short *)(part + 10) <= 0)
        vaDeletePart_Metropolis(part);

    /* Retail reloads the countdown even on the deletion path. */
    ticks = *(short *)(part + 10);
    if (ticks > 64)
        *(unsigned *)(part + 4) = ((unsigned)(128 - ticks) << 24) | 0x808080;
    else
        *(unsigned *)(part + 4) = ((unsigned)ticks << 24) | 0x808080;
}
