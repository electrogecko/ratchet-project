// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC410 D_001DC414 D_001DC418

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int D_001DC414, D_001DC410;
extern float D_001DC418;
extern void randomScatterVectorWide_Metropolis(unsigned char *, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void *vaPartType66SpawnDampedVelocity_Metropolis(float *, float *, int);

void effectTargetListEmitterSpawnGroundFlash_Metropolis(const float *origin)
{
    float temp[2][4] __attribute__((aligned(16)));
    int life;
    float low, high;

    randomScatterVectorWide_Metropolis((unsigned char *)temp[0], 0.25f, 0.75f);
    low = 2.0f;
    high = 3.0f;

    /* Reload the origin and subtract it from the stored world position. */
    {
        UyaQuadword point = loadVector(temp[0]);
        UyaQuadword position = loadVector(origin);
        UyaQuadword delta;
        register UyaQuadword second __asm__("vf2");

        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(position));
        __asm__ ("lqc2 %0,%1" : "=j"(second) : "m"(*(const UyaQuadword *)origin), "j"(point));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)temp[0]) : "j"(point), "f"(high));
        delta = loadVector(temp[0]);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(second));
        storeVector(temp[1], delta);
    }

    vecScale_Metropolis(temp[1], temp[1],
                        randomFloatRange_Metropolis(low, high) * (1.0f / 60.0f));
    temp[1][2] += D_001DC418;
    life = randomIntRangeInclusive_Metropolis(D_001DC414, D_001DC410);
    vaPartType66SpawnDampedVelocity_Metropolis(temp[0], temp[1], life);
}
