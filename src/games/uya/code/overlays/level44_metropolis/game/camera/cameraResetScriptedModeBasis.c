// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_0024A190[];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);

void cameraResetScriptedModeBasis_Metropolis(u8 *camera)
{
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    u8 *view = D_0024A190[*(int *)(camera + 148)].bytes;
    float *source;
    float *right = (float *)(camera + 16);

    vecNormalizeToLength_Metropolis(axis, (float *)(*(u8 **)(view + 240) + 224), 1.f);
    vecScale_Metropolis(offset, axis, 1.6f);
    {
        UyaQuadword basis = *(UyaQuadword *)axis;
        UyaQuadword left = loadVector((float *)(view + 64));
        UyaQuadword shift = loadVector(offset);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(left) : "j"(shift));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(camera + 48)) : "j"(left) : "memory");
        source = *(float **)((unsigned)D_0024A190[*(int *)(camera + 148)].bytes - 252);
        *(UyaQuadword *)(camera + 32) = basis;
    }

    vecCross_Metropolis(right, source, axis);
    vecNormalizeToLength_Metropolis(right, right, 1.f);
    vecCross_Metropolis((float *)camera, axis, right);
    *(UyaQuadword *)(camera + 64) = *(UyaQuadword *)camera;
}
