// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_chunk.h"
#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern float D_0025BA30[4];
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern int vaCollsphereFix_Metropolis(float *, float, int, int);

int chunkDoCollisionSphere_Metropolis(unsigned char *obj)
{
    register int result __asm__("$2");
    ChunkState *data = *(ChunkState **)(obj + 104);
    float *pos = (float *)(obj + 16);
    float center[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float base[4] __attribute__((aligned(16)));
    float saved[4] __attribute__((aligned(16)));
    register UyaQuadword hit __asm__("vf1"), offset __asm__("vf1");
    register UyaQuadword initial __asm__("vf1");
    UyaQuadword position;

    vecTransformByMatrix3_Metropolis(center, data->center, obj + 192);
    storeLoadedSumXYZ(center, center, pos);
    if (vaCollsphereFix_Metropolis(center, data->radius, 2, data->mask)) {
        /* Move the object by the difference between resolved and tested centers. */
        initial = loadVector(center);
        storeParticleVector(saved, initial);
        __asm__ ("lqc2 %0,%1" : "=j"(position) : "m"(*(UyaQuadword *)pos));
        __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(*D_0025BA30));
        storeVector(base, position);
        result = 1;
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(hit) : "j"(loadParticleVector(saved)));
        storeVector(delta, hit);
        offset = loadParticleVector(delta);
        position = loadParticleVector(base);
        __asm__ ("vadd.xyz %0,%1,%0" : "+j"(offset) : "j"(position));
        storeVector(pos, offset);
        return result;
    }
    return 0;
}
