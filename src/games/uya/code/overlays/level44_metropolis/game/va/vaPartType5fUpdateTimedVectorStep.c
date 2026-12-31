// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);

void vaPartType5fUpdateTimedVectorStep_Metropolis(unsigned char *part)
{
    float *velocity = (float *)((unsigned)part + 48);
    float speed;
    float previous[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    /* Retail saves the old position even though the copy is not read again. */
    *(UyaQuadword *)previous = *(UyaQuadword *)(part + 16);
    storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), velocity);
    velocity[2] -= velocity[3];
    speed = vecLength_Metropolis(velocity);
    vecNormalizeToLength_Metropolis(offset, velocity, speed * 0.4f);
    {
        UyaQuadword result, delta;

        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvsub.xyz %0,%0,%1"
                 : "=j"(result), "=j"(delta)
                 : "m"(*(UyaQuadword *)(part + 16)), "m"(*(UyaQuadword *)offset));
        storeParticleVector((float *)(part + 32), result);
    }
    *(float *)(part + 44) = 1.0f;

    if (*(short *)(part + 10) < part[8]) {
        unsigned color = ((unsigned)(int)((float)*(short *)(part + 10) / part[8] * 127.0f) << 24) | 0xFFFFFF;
        *(unsigned *)(part + 12) = color;
        *(unsigned *)(part + 4) = color;
    }
}
