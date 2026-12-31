// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
extern u8 *D_002486A4;
extern Vector D_0025BA30[];
extern u8 *cameraFindFocusVolumeAtPosition_Metropolis(float *);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);

int cameraTryBuildFocusPair_Metropolis(float *pos, float radius)
{
    Vector point, delta;
    u8 *volume, *transform;
    float distance, inv;

    *(UyaQuadword *)point = *(UyaQuadword *)pos;
    volume = cameraFindFocusVolumeAtPosition_Metropolis(point);
    if (volume) {
        float *outer = D_0025BA30[0];

        /* The inner endpoint immediately precedes the outer endpoint. */
        __asm__("" : "+r"(outer));
        transform = D_002486A4 + *(int *)(volume + 20) * 128;
        storeLoadedDifferenceXYZ(delta, pos, (float *)(transform + 48));
        distance = vecLength_Metropolis((float *)transform);
        inv = 1.f / vecLength_Metropolis(delta);

        vecScale_Metropolis(outer, delta, (distance + radius) * inv);
        vecScale_Metropolis((float *)((unsigned)outer - 16), delta, distance * inv);
        {
            UyaQuadword value, center;
            __asm__ ("lqc2 %0,%1" : "=j"(value) : "m"(D_0025BA30[0][0]));
            center = loadVector((float *)(transform + 48));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(center));
            __asm__ ("sqc2 %1,%0" : "=m"(D_0025BA30[0]) : "j"(value));
        }
        storeLoadedSumXYZ((float *)((unsigned)outer - 16),
                          (float *)((unsigned)outer - 16), (float *)(transform + 48));
        return 1;
    }
    return 0;
}
