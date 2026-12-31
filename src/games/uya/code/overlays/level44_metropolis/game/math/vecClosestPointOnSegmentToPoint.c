// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

float vecClosestPointOnSegmentToPoint_Metropolis(float *out, float *start, float *end, float *point)
{
    Vector direction, offset;
    float t;
    UyaQuadword a = loadVector(end);
    UyaQuadword b = loadVector(point);
    register UyaQuadword x __asm__("vf1") = loadVector(start);

    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(x));
    /* Keep the point live in vf2 when reloading the start position. */
    __asm__ ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)start), "j"(b) : "memory");
    __asm__ ("vsub.xyz %0,%1,%0" : "+j"(x) : "j"(b));
    __asm__ ("sqc2 %1,%0" : "=m"(direction) : "j"(a));
    __asm__ ("sqc2 %1,%0" : "=m"(offset) : "j"(x));

    t = vecDot3_Metropolis(direction, offset);
    t /= vecDot3_Metropolis(direction, direction);
    t = t < 0.0f ? 0.0f : t;
    t = t > 1.0f ? 1.0f : t;

    vecScale_Metropolis(direction, direction, t);
    storeLoadedSumXYZ(out, start, direction);
    return t;
}
