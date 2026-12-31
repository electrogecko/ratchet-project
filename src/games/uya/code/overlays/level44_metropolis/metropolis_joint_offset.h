#ifndef UYA_METROPOLIS_JOINT_OFFSET_H
#define UYA_METROPOLIS_JOINT_OFFSET_H

#include "metropolis_vector.h"

extern const float D_00249FC0[4];

static inline UyaQuadword loadReferencePosition(unsigned int high)
{
    UyaQuadword vector;

    __asm__ ("lqc2 %0,%%lo(%1)(%2)" : "=j"(vector)
             : "i"(D_00249FC0), "r"(high) : "memory");
    return vector;
}

/* Read the joint and reference vectors together before normalizing
 * the offset. The reference uses a signed low displacement. */
static inline void jointReferenceDelta(float *delta, const float *joint)
{
    unsigned int high;
    UyaQuadword pos, source;

    __asm__ volatile ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00249FC0));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(pos) : "m"(*(const UyaQuadword *)joint));
    source = loadReferencePosition(high);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(source) : "j"(pos));
    storeVector(delta, source);
}

#endif
