// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeInt_Metropolis(int *time);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType1bUpdateMoveAlphaLifetime_Metropolis(unsigned char *part)
{
    int *data = (int *)(part + 0x20);
    int *time = data + 4;
    unsigned int alpha;
    unsigned int *color = (unsigned int *)(part + 4);
    UyaQuadword pos, delta;

    /* Advance xyz while retaining the position vector's w lane. */
    __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1"
             : "=&j"(pos), "=&j"(delta)
             : "m"(*(const UyaQuadword *)(part + 16)), "m"(*(const UyaQuadword *)(part + 32))
             : "memory");
    storeParticleVector((float *)(part + 16), pos);

    alpha = (data[6] * data[4]) / data[5];
    *color = (*color & 0xFFFFFF) + (alpha << 24);
    if (vaFastDecTimeInt_Metropolis(time))
        vaDeletePart_Metropolis(part);
}
