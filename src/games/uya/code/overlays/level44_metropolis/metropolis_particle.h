#ifndef UYA_METROPOLIS_PARTICLE_H
#define UYA_METROPOLIS_PARTICLE_H

#include "metropolis_quadword.h"

/* Position and callback data share a particle allocation. Keep scalar
 * accesses on their original side of the VU0 memory operations. */
static inline UyaQuadword loadParticleVector(const float *src)
{
    UyaQuadword value;
    __asm__ ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src) : "memory");
    return value;
}

static inline void storeParticleVector(float *out, UyaQuadword value)
{
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(value) : "memory");
}

static inline void advanceLoadedParticle(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadParticleVector(vector);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadParticleVector(offset)) : "memory");
    storeParticleVector(out, result);
}

static inline void advanceParticle(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)vector;
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset) : "memory");
    storeParticleVector(out, result);
}

#endif
