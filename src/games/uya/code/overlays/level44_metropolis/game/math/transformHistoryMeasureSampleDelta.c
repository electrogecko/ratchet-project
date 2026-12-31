// shelf-compile-profile: g8_opt_stack_vu0_nosched1_ps2eeas_g0

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern float vaFastArcSin_Metropolis(float);

float transformHistoryMeasureSampleDelta_Metropolis(const float *first, const float *center,
                                                      const float *last)
{
    Vector u, v, tmp[4];
    register UyaQuadword x __asm__("vf1");
    UyaQuadword y, z;
    register float *out __asm__("$4");

    /* Load both samples before reusing the center register for the last one. */
    __asm__ volatile ("lqc2 %0,%2\n\tlqc2 %1,%3"
                      : "=j"(x), "=j"(y)
                      : "m"(*(const UyaQuadword *)first), "m"(*(const UyaQuadword *)center));
    storeVector(tmp[0], y);
    out = u;
    __asm__ ("" : : "r"(out));
    storeVector(tmp[3], loadVector(last));

    /* Difference vectors keep the center and last w lanes respectively. */
    y = loadVector(tmp[0]);
    __asm__ ("vsub.xyz %0,%1,%0" : "+j"(y) : "j"(x));
    storeVector(tmp[2], y);
    z = loadVector(tmp[3]);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(z) : "j"(loadVector(center)));

    __asm__ ("sqc2 %2,%0\n\tlqc2 %1,%3"
             : "=m"(*(UyaQuadword *)tmp[3]), "=j"(x)
             : "j"(z), "m"(*(UyaQuadword *)tmp[2]));
    __asm__ ("sqc2 %2,%0\n\tsqc2 %3,%1"
             : "=m"(*(UyaQuadword *)u), "=m"(*(UyaQuadword *)v)
             : "j"(x), "j"(z));

    vecNormalizeToLength_Metropolis(out, u, 1.f);
    vecNormalizeToLength_Metropolis(v, v, 1.f);
    return 1.5707963267948966f - vaFastArcSin_Metropolis(vecDot3_Metropolis(u, v));
}
