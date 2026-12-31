// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector start, end, gap, first, second;
} Link;

extern void func_00451950(float *, const float *, const float *, const float *, const float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);

void effectMultiTargetLinkBuildSegmentPoints_Metropolis(Vector *points, int count, Link *link, float radius)
{
    Vector first, second, delta;
    float step = 1.0f / (count - 2);
    int i;

    /* Load the end vector before storing the first adjusted control point. */
    {
        UyaQuadword a = loadVector(link->start);
        UyaQuadword b, result;
        register UyaQuadword other __asm__("$3") = *(UyaQuadword *)link->second;
        *(UyaQuadword *)first = *(UyaQuadword *)link->first;
        result = loadVector(first);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(a));
        __asm__ ("lqc2 %0,%3\n\tsqc2 %2,%1"
                 : "=&j"(b), "=m"(*(UyaQuadword *)first)
                 : "j"(result), "m"(*(const UyaQuadword *)link->end));
        __asm__ ("" : "+r"(other) : "m"(*(UyaQuadword *)first));
        *(UyaQuadword *)second = other;
        result = loadVector(second);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(b));
        storeVector(second, result);
    }

    for (i = 0; i < count - 1; ++i) {
        func_00451950(points[i], link->start, link->end, first, second, i * step);
        if (i > 0 && i < count - 2) {
            delta[3] = 0;
            delta[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
            delta[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
            delta[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
            vecNormalizeToLength_Metropolis(delta, delta, radius);
            storeLoadedSumXYZ(points[i], points[i], delta);
        }
    }

    /* Extrapolate the final point from the preceding segment. */
    storeLoadedDifferenceXYZ(delta, points[count - 2], points[count - 3]);
    storeLoadedSumXYZ(points[count - 1], points[count - 2], delta);
}
