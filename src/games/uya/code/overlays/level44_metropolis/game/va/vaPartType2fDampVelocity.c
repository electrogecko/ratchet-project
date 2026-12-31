// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType2fDampVelocity_Metropolis(unsigned char *part)
{
    float *velocity = (float *)(part + 0x20);
    float *position = (float *)(part + 0x10);

    vecScale_Metropolis(velocity, velocity, 0.975f);
    {
        UyaQuadword pos, delta;

        /* Add the damped velocity to xyz and keep the position w lane. */
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1"
                 : "=&j"(pos), "=&j"(delta)
                 : "m"(*(const UyaQuadword *)position), "m"(*(const UyaQuadword *)velocity)
                 : "memory");
        storeParticleVector(position, pos);
    }

    {
        register unsigned color __asm__("$2");
        unsigned step = 0xfe000000;

        *(float *)(part + 12) += 14700.0f;
        color = *(unsigned *)(part + 4) + step;
        part[8] += *((unsigned char *)velocity + 16);
        *(unsigned *)(part + 4) = color;
        if ((int)color < 0)
            vaDeletePart_Metropolis(part);
    }
}
