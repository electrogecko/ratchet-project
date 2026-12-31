// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_24A040[], D_24A0A0[];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern float vaFastArcSin_Metropolis(float);
extern float cameraEaseAngleSpring_Metropolis(float *, float, float, float, float, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);

void cameraRecomputeTargetOrbitVectors_Metropolis(u8 *camera)
{
    float point[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    u8 *view = D_24A040[*(int *)(camera + 148)].bytes;
    u8 *player = view + 336;
    u8 *p = *(u8 **)(camera + 112);
    float *ease = (float *)(p + 48);
    float *basis, *right;
    float angle, rotation;

    *(UyaQuadword *)point = *(UyaQuadword *)(view + 400);
    point[2] += *(float *)(p + 140);
    storeLoadedDifferenceXYZ(dir, point, (float *)(camera + 48));
    vecNormalizeToLength_Metropolis(dir, dir, 1.f);

    angle = 1.57079633f - vaFastArcSin_Metropolis(vecDot3_Metropolis(dir, (float *)camera));
    if (*(int *)(player + 256) == 36) {
        *(float *)(p + 48) += .017f;
        if (*(float *)(p + 48) > 1.f)
            *(float *)(p + 48) = 1.f;
        rotation = angle * *(float *)(p + 48);
    } else {
        rotation = cameraEaseAngleSpring_Metropolis(ease, 0.f, angle, .02f, .175f, 0.f);
    }

    basis = (float *)(camera + 64);
    vecCross_Metropolis(axis, dir, basis);
    right = (float *)(camera + 16);
    vecRotateAroundAxis_Metropolis((float *)camera, basis, axis, rotation);
    vecNormalizeToLength_Metropolis(basis, (float *)camera, 1.f);
    *(UyaQuadword *)camera = *(UyaQuadword *)basis;
    {
        u8 *updatedView = D_24A0A0[*(int *)(camera + 148)].bytes;
        vecCross_Metropolis(right, (float *)camera, (float *)(updatedView + 32));
    }
    vecNormalizeToLength_Metropolis(right, right, 1.f);
    vecCross_Metropolis((float *)(camera + 32), right, (float *)camera);
}
