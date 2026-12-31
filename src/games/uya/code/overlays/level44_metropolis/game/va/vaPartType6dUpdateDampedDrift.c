// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecCopy4_Metropolis(float *out, const float *src);
extern void guiResolvePlayerRelativeVector_Metropolis(void *ctx, float *position, float *out);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType6dUpdateDampedDrift_Metropolis(unsigned char *part)
{
    float drift[4] __attribute__((aligned(16)));
    unsigned char *state = (unsigned char *)((unsigned)part + 32);
    float *position = (float *)(part + 16);
    unsigned color;
    register UyaQuadword next __asm__("vf1");
    UyaQuadword other;

    vecCopy4_Metropolis(position, position);
    if (--*(int *)(state + 16) < 0)
        *(int *)(state + 16) = 0;
    part[8]++;

    /* The first add takes W from velocity, then writes the result to position. */
    __asm__ ("lqc2 %1,%3\n\tlqc2 %0,%2"
             : "=j"(next), "=j"(other)
             : "m"(*(UyaQuadword *)state), "m"(*(UyaQuadword *)position) : "memory");
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(next) : "j"(other));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)position) : "j"(next) : "memory");

    *(float *)(part + 12) += 1575.0f;
    vecScale_Metropolis((float *)state, (float *)state, 0.99f);

    guiResolvePlayerRelativeVector_Metropolis(0, position, drift);
    {
        int lowRed = part[4];

        __asm__ ("slti %0,%0,32" : "+r"(lowRed));
        vecScale_Metropolis(drift, drift, lowRed ? 0.0015f : -0.00075f);
    }

    next = loadVector((float *)state);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(next) : "j"(loadVector(drift)));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)state) : "j"(next) : "memory");

    color = vaColorLerpFunc_Metropolis(*(unsigned *)(part + 4) & 0xFFFFFF, 0, 0.025f);
    *(unsigned *)(part + 4) = color | (*(unsigned *)(state + 16) << 24);
    if (!*(int *)(state + 16))
        vaDeletePart_Metropolis(part);
}
