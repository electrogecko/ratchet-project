// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC2FC

#include "metropolis_vector.h"

extern int D_001DC2FC;
extern int fastBsphereCheck_Metropolis(float *, float);
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern void teamDamageObjectiveEmitDebrisParticleSet_Metropolis(float, const float *, int, int, int);

void teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(
    float height, float spread, float scatter, float scale,
    float *obj, int particleCount, int sprayArgument, int chanceDivisor)
{
    float sphere[4] __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    int i;
    int spray = sprayArgument;
    register float radius __asm__("$f21") = scale;
    float distance;

    spray = (spray != 511) ? spray : 255;
    {
        register UyaQuadword pos __asm__("$2") = *(UyaQuadword *)(obj + 4);
        *(UyaQuadword *)sphere = pos;
    }
    sphere[3] = radius * 2.0f;
    distance = 128.0f;
    if (spray > 128) distance = (float)spray;
    if (fastBsphereCheck_Metropolis(sphere, distance) < 0)
        return;

    randomScatterVectorWide_Metropolis(center, spread * 0.8f, spread * 1.2f);
    center[2] += height;
    storeLoadedSumXYZ(center, center, obj + 4);

    for (i = 0; i < D_001DC2FC; ) {
        i++;
        randomScatterVectorWide_Metropolis(point, scatter * 0.7f, scatter * 1.3f);
        {
            /* Load the center first to preserve its w component. */
            UyaQuadword sum, delta;
            __asm__ volatile ("lqc2 %0,%1" : "=j"(sum) : "m"(*(UyaQuadword *)center));
            __asm__ volatile ("lqc2 %0,%1" : "=j"(delta) : "m"(*(UyaQuadword *)point));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(delta));
            storeVector(point, sum);
        }
        teamDamageObjectiveEmitDebrisParticleSet_Metropolis(
            radius * 0.75f, point, particleCount, spray, chanceDivisor);
    }
}
