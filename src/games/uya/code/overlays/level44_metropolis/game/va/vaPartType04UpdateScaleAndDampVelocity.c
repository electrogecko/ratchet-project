// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas
// shelf-hoist-only: D_001D7D60

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern unsigned colorLerpFuncWrapper_Metropolis(unsigned from, unsigned to, float t);
extern float D_001D7D60;

void vaPartType04UpdateScaleAndDampVelocity_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float *position = (float *)(part + 16);
    float result[4] __attribute__((aligned(16)));
    int duration = *(int *)(state + 28);
    UyaQuadword point, drift;

    *(float *)(part + 12) = (*(short *)(state + 24) *
        (duration - *(short *)(part + 10)) / duration + *(short *)(state + 26)) * 1000.0f;
    vecScale_Metropolis((float *)state, (float *)state, 0.98f);
    {
        UyaQuadword velocity = loadParticleVector((float *)state);
        UyaQuadword current = loadParticleVector(position);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(current) : "j"(velocity));
        storeParticleVector(position, current);
    }

    /* The GP symbol names lane zero of an aligned four-lane drift vector. */
    point = loadParticleVector(position);
    __asm__ ("lqc2 %0,%1" : "=j"(drift) : "m"(D_001D7D60) : "memory");
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(drift));
    storeParticleVector(position, point);
    storeParticleVector(result, point);

    part[8]++;
    *(unsigned *)(part + 4) = colorLerpFuncWrapper_Metropolis(
        *(unsigned *)(state + 20), *(unsigned *)(state + 16),
        (float)*(short *)(part + 10) / *(int *)(state + 28));
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
