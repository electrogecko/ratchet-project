// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC408

#include "metropolis_vector.h"

extern float D_001DC408;
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int packRgbBytesMaybeSwap_Metropolis(int, int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType0fSpawnColorLerpMoveSpin_Metropolis(float *, float *, int, int, int, int, int, int, int, float);

void func_004285F0(float *pos)
{
    float point[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float size;
    int first, last, life;

    randomScatterVectorWide_Metropolis(point, 0.25f, 0.75f);
    {
        /* Keep the intermediate world position before subtracting the origin. */
        UyaQuadword v = loadVector(point);
        UyaQuadword delta = *(UyaQuadword *)pos;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(delta));
        storeVector(point, v);
    }
    storeLoadedDifferenceXYZ(velocity, point, pos);
    vecScale_Metropolis(velocity, velocity, randomFloatRange_Metropolis(1.0f, 3.0f) * 0.016666667f);

    size = D_001DC408;
    first = packRgbBytesMaybeSwap_Metropolis(0x4f007fff, 0);
    last = packRgbBytesMaybeSwap_Metropolis(0x1f00007f, 0);
    life = randomIntRangeInclusive_Metropolis(20, 35);
    vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
        pos, velocity, first, last, life, 1, -1, -1, 0, size * 40000.0f);
}
