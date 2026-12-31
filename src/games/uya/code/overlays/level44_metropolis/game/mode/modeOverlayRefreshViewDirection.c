// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16
// shelf-hoist-only: D_001D71D0

#include "metropolis_vector.h"

extern float D_00249FC0[], D_00249FE0[], D_002482D0[];
extern float D_001D71D0[4];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void matrixFromEuler3x3_Metropolis(float *, float *);
extern void matrixMultiply3x3_Metropolis(float *, float *, float *);
extern void vecCross_Metropolis(float *, float *, float *);
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLengthWrapper_Metropolis(float *, float *, float);
extern void dampSignedFloatTowardTarget_Metropolis(float *, float, float, float, float);
extern void matrixBuildRotation3x3FromVector_Metropolis(float *, float *);

void modeOverlayRefreshViewDirection_Metropolis(float *rate, int immediate)
{
    float turn[12] __attribute__((aligned(16)));
    float view[12] __attribute__((aligned(16)));
    float euler[12] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float step;

    {
        register UyaQuadword origin __asm__("vf2");
        UyaQuadword target;

        __asm__ ("lqc2 %0,%1" : "=j"(origin) : "i"(D_002482D0));
        __asm__ ("lqc2 %0,%1" : "=j"(target) : "m"(D_00249FC0[0]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(target) : "j"(origin));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)dir) : "j"(target) : "memory");
    }

    vecNormalizeToLength_Metropolis(dir, dir, 1.f);
    matrixFromEuler3x3_Metropolis(euler, D_001D71D0);
    matrixMultiply3x3_Metropolis(view, D_00249FC0 + 8, euler);
    vecCross_Metropolis(axis, view, dir);
    step = vecLength_Metropolis(axis) * .5f;

    if (immediate)
        vecNormalizeToLengthWrapper_Metropolis(axis, axis, -step);
    else {
        dampSignedFloatTowardTarget_Metropolis(rate, step, .00058177643f, .00058177643f, .052359883f);
        vecNormalizeToLengthWrapper_Metropolis(axis, axis, -*rate);
    }

    matrixBuildRotation3x3FromVector_Metropolis(axis, turn);
    matrixMultiply3x3_Metropolis(D_00249FE0, turn, D_00249FE0);
}
