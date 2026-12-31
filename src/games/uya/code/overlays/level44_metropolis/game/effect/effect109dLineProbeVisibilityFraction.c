// shelf-compile-profile: g8_opt_stack_vu0_fpu2_sideprobe_ps2eeas

#include "metropolis_vector.h"

static inline void probePoint(float *out, const float *delta, const float *source)
{
    register UyaQuadword point __asm__("vf2") = loadVector(source);
    register UyaQuadword result __asm__("vf1") = loadVector(delta);

    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(point));
    storeVector(out, result);
}

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { // 0xe0
    /* 0x00 */ char pad[208];
    /* 0xd0 */ Vector side;
} Moby;

extern Vector D_0025BA20;
extern float vecDistance_Metropolis(const float *, const float *);
extern int vaCollLineFix_Metropolis(const float *, const float *, int, Moby *, int);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);

float effect109dLineProbeVisibilityFraction_Metropolis(const float *start, const float *end,
        int flags, Moby *moby, float width)
{
    Vector delta[2], to[2], from[2];
    register float length __asm__("$f20");

    *(UyaQuadword *)delta[1] = *(UyaQuadword *)delta[0] = *(UyaQuadword *)moby->side;
    length = vecDistance_Metropolis(start, end);
    if (vaCollLineFix_Metropolis(start, end, flags, moby, 0))
        goto hit;

    vecNormalizeToLength_Metropolis(delta[0], delta[0], width);
    __asm__ ("" : : "r"(start), "r"(end));
    probePoint(from[0], delta[0], start);
    probePoint(to[0], delta[0], end);
    if (vaCollLineFix_Metropolis(from[0], to[0], flags, moby, 0))
        goto hit;

    vecNormalizeToLength_Metropolis(delta[1], delta[1], -width);
    __asm__ ("" : : "r"(start), "r"(end));
    probePoint(from[1], delta[1], start);
    probePoint(to[1], delta[1], end);
    if (!vaCollLineFix_Metropolis(from[1], to[1], flags, moby, 0))
        return 1.0f;

hit:
    return vecDistance_Metropolis(start, D_0025BA20) / length;
}
