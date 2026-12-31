// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern void vecScale_Metropolis(float *, float *, float);

float vecProjectPointOntoLineSegment_Metropolis(float *out, float *start, float *end, float *point)
{
    Vector direction, across, offset, side;
    float det, clipped;
    register float scale __asm__("$f4");
    float t, one, x, y;
    UyaQuadword segment = loadVector(end);
    register UyaQuadword origin __asm__("vf1") = loadVector(start);
    UyaQuadword target;

    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(segment) : "j"(origin));
    __asm__ ("lqc2 %0,%1" : "=j"(origin) : "m"(*(UyaQuadword *)start) : "memory");
    target = loadVector(point);
    __asm__ ("sqc2 %1,%0" : "=m"(direction) : "j"(segment));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(origin) : "j"(target));
    __asm__ ("sqc2 %1,%0" : "=m"(offset) : "j"(origin));

    {
        UyaQuadword p, q;

        /* Only the XY components of this perpendicular enter the determinant. */
        __asm__ ("lqc2 %0,%1" : "=j"(p) : "m"(*(UyaQuadword *)point) : "memory");
        q = loadVector(point);
        side[0] = direction[1];
        side[1] = -direction[0];
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(p) : "j"(loadVector(side)));
        storeVector(side, p);
        origin = loadVector(side);
        __asm__ ("vsub.xyz %0,%1,%0" : "+j"(origin) : "j"(q));
        __asm__ ("sqc2 %1,%0" : "=m"(across) : "j"(origin) : "memory");
    }

    det = direction[1] * across[0] - direction[0] * across[1];
    if (__builtin_fabsf(det) < 0.0001f) {
        *(UyaQuadword *)out = *(UyaQuadword *)start;
        return 0.0f;
    }

    /* Return the line parameter even when the output stops at an endpoint. */
    one = 1.0f;
    scale = one / det;
    x = offset[0];
    y = offset[1];
    t = across[1] * x - across[0] * y;
    t *= scale;
    clipped = t < 0.0f ? 0.0f : t;
    clipped = clipped > one ? one : clipped;
    vecScale_Metropolis(out, direction, clipped);
    storeLoadedSumXYZ(out, out, start);
    return t;
}
