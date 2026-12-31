// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern float randomFloatRange_Metropolis(float, float);
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern void weaponImpactBurstRandomVariant_Metropolis(u8 *, float *, int, int, int, float *, float, float, float, float, float);

void weaponImpactBurstEmitParticleArc_Metropolis(
    u8 *obj, float *origin, int type, int color, int flags, float *axis,
    float a, float b, float c, float width, float depth, float d, float e)
{
    float point[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    u8 *state = *(u8 **)(obj + 104);

    clearQuadword(point);
    if (!state[190]) {
        point[0] = randomFloatRange_Metropolis(-width, width);
        point[1] = randomFloatRange_Metropolis(-width, width);
        point[2] = randomFloatRange_Metropolis(0.0f, depth);
        if (*(int *)(state + 180) & 128) point[1] *= 0.2625f;
    } else {
        randomScatterVectorWide_Metropolis(point, -width, width);
        vecScale_Metropolis(offset, axis, randomFloatRange_Metropolis(0.0f, depth));
        {
            /* Add xyz in offset order to keep the scaled axis w. */
            UyaQuadword sum, delta;
            __asm__ volatile ("lqc2 %0,%1" : "=j"(sum) : "m"(*(UyaQuadword *)offset));
            __asm__ volatile ("lqc2 %0,%1" : "=j"(delta) : "m"(*(UyaQuadword *)point));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(delta));
            storeVector(point, sum);
        }
    }

    addLoadedOffset(point, point, origin);
    weaponImpactBurstRandomVariant_Metropolis(obj, point, type, color, flags, axis, a, b, c, d, e);
}
