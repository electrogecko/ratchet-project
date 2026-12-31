#ifndef UYA_METROPOLIS_VECTOR_H
#define UYA_METROPOLIS_VECTOR_H

#include "metropolis_quadword.h"

/* ProDG's j constraint allocates VU0 registers. An xyz operation keeps
 * the w component from its first operand. */
static inline void addOffset(float *out, const float *src, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)src;
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    *(UyaQuadword *)out = result;
}

static inline void subtractOffset(float *out, const float *src, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)src;
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    *(UyaQuadword *)out = result;
}

static inline void addTranslation(float *vector, const void *translation)
{
    addOffset(vector, vector, (const float *)translation);
}

/* A VU0 store constraint lets the scheduler restore independent saved
 * registers while the vector result is in flight. */
static inline void storeVector(float *out, UyaQuadword value)
{
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(value));
}

static inline void storeSumXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)vector;
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    storeVector(out, result);
}

static inline void storeDifferenceXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)vector;
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    storeVector(out, result);
}

/* Use explicit VU0 reads when the scheduler must see each aligned
 * load separately from the arithmetic. */
static inline UyaQuadword loadVector(const float *src)
{
    UyaQuadword value;
    __asm__ ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src));
    return value;
}

static inline void addLoadedOffset(float *out, const float *src, const float *offset)
{
    UyaQuadword result = loadVector(src);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
    *(UyaQuadword *)out = result;
}

static inline void subtractLoadedOffset(float *out, const float *src, const float *offset)
{
    UyaQuadword result = loadVector(src);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
    *(UyaQuadword *)out = result;
}

static inline void storeLoadedDifferenceXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadVector(vector);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
    storeVector(out, result);
}

static inline void storeLoadedSumXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadVector(vector);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
    storeVector(out, result);
}

#endif
