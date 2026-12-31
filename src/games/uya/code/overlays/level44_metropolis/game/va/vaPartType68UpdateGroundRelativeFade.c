// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DCFB4

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecCopy4_Metropolis(float *out, const float *src);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vaFastSinf_Metropolis(float radians);
extern float D_00249FC8[];
extern int D_00248844;
extern int D_001DCFB4;
/* Base of the quadword read by VU0. */
extern float D_00248850;
extern int D_002412AC;
extern float D_00249FF0[4];

void vaPartType68UpdateGroundRelativeFade_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float offset[4] __attribute__((aligned(16)));
    UyaQuadword point, drift;

    if (*(float *)(part + 24) - D_00249FC8[0] < -7.0f ||
        (*(int *)(state + 20) && vaFastDecTimeShort_Metropolis((short *)(part + 10)))) {
        int alpha = --*(int *)(state + 16);

        if (alpha <= 0) {
            vaDeletePart_Metropolis(part);
            /* Both counter names resolve to the same word with the game GP. */
            D_001DCFB4 = D_00248844 - 1;
            return;
        }
        *(unsigned *)(part + 4) = (*(unsigned *)(part + 4) & 0xFFFFFF) + ((unsigned)alpha << 24);
    } else if ((*(int *)(part + 4) >> 24) < *(int *)(state + 16)) {
        *(unsigned *)(part + 4) += 0x1000000;
    }

    if (!((unsigned)part & 0x80))
        part[8] += 2;
    else
        part[8] -= 2;

    {
        UyaQuadword velocity, current;
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %1,%1,%0"
                 : "=j"(velocity), "=j"(current)
                 : "m"(*(UyaQuadword *)state), "m"(*(UyaQuadword *)(part + 16)) : "memory");
        storeParticleVector((float *)(part + 16), current);
    }
    point = loadParticleVector((float *)(part + 16));
    __asm__ ("lqc2 %0,%1" : "=j"(drift) : "m"(D_00248850) : "memory");
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(drift));
    storeParticleVector((float *)(part + 16), point);
    vecCopy4_Metropolis((float *)(part + 16), (float *)(part + 16));
    if (!*(int *)(state + 20)) {
        int period = *(short *)(part + 10);
        float phase = (float)(D_002412AC & (period - 1)) / period;
        float wave = vaFastSinf_Metropolis(phase * 6.2831855f);

        vecScale_Metropolis(offset, D_00249FF0, wave * 0.016666668f);
        storeLoadedSumXYZ((float *)(part + 16), offset, (float *)(part + 16));
    }
}
