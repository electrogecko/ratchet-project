// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecCopy4_Metropolis(UyaQuadword *out, UyaQuadword *src);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern float randomFloatRange_Metropolis(float low, float high);
extern void func_004C4048(int a, int b);

void vaPartType6eUpdateColorJitter_Metropolis(unsigned char *part)
{
    unsigned char *state = (unsigned char *)((unsigned)part + 32);
    float *position = (float *)(part + 16);
    float life = (float)*(short *)(part + 10) / *(int *)(state + 24);
    int alpha = (int)(*(int *)(state + 16) * life);
    unsigned color = vaColorLerpFunc_Metropolis(0, *(unsigned *)(state + 20), life * 0.5f);

    part[8]++;
    *(float *)(part + 12) += randomFloatRange_Metropolis(0.004f, 0.012f) * 210000.0f;
    {
        UyaQuadword point, velocity;

        __asm__ ("lqc2 %1,%3\n\tlqc2 %0,%2"
                 : "=j"(point), "=j"(velocity)
                 : "m"(*(UyaQuadword *)position), "m"(*(UyaQuadword *)state) : "memory");
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(velocity));
        storeParticleVector(position, point);
    }
    vecScale_Metropolis((float *)state, (float *)state, 0.99f);

    /* Retail calls both helpers even when source and destination coincide. */
    vecCopy4_Metropolis((UyaQuadword *)position, (UyaQuadword *)position);
    func_004C4048((int)state, (int)state);
    *(unsigned *)(part + 4) = color | ((unsigned)alpha << 24);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
