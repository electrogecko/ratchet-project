// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_24A040[];
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vaFastArcTan_Metropolis(float, float);

void cameraInitTargetOrbitMode_Metropolis(u8 *camera)
{
    u8 *view = D_24A040[*(int *)(camera + 148)].bytes;
    u8 *player = view + 336;
    u8 *p = *(u8 **)(camera + 112);
    u8 *target = p + 64;
    u8 *settings, *follow, *spring, *data, *orbit;

    *(float *)(target + 76) = 1.5f;
    *(float *)(target + 72) = .209439516f;
    *(float *)(target + 88) = .00174532924f;
    *(float *)(target + 92) = -.0043633231f;
    *(int *)(target + 64) = 0;
    *(int *)(target + 68) = *(int *)(player + 240);

    settings = *(u8 **)(camera + 112) + 160;
    *(float *)settings = 4.64f;
    *(float *)(settings + 4) = .5f;
    *(float *)(settings + 16) = 2.f;
    *(float *)(settings + 20) = .05f;

    follow = *(u8 **)(camera + 112);
    clearQuadword(follow);
    *(float *)(follow + 16) = .01f;
    *(float *)(follow + 20) = .3f;
    *(short *)(follow + 30) = 120;
    *(short *)(follow + 28) = 0;
    *(int *)(follow + 24) = 0;

    spring = *(u8 **)(camera + 112) + 48;
    *(float *)(spring + 4) = .02f;
    *(float *)(spring + 8) = .2f;
    *(int *)(spring + 12) = 0;
    *(int *)spring = 0;

    data = *(u8 **)(camera + 112);
    orbit = data + 184;
    *(int *)(orbit + 4) = 0;

    *(UyaQuadword *)(camera + 48) = *(UyaQuadword *)(*(u8 **)(view + 84) + 48);
    *(UyaQuadword *)camera = *(UyaQuadword *)*(u8 **)(view + 84);
    *(UyaQuadword *)(camera + 16) = *(UyaQuadword *)(*(u8 **)(view + 84) + 16);
    *(UyaQuadword *)(camera + 32) = *(UyaQuadword *)(*(u8 **)(view + 84) + 32);
    *(UyaQuadword *)(camera + 64) = *(UyaQuadword *)camera;
    *(short *)(camera + 126) = 0;

    if (*(int *)(player + 256) == 43 || *(int *)(player + 256) == 44) {
        *(float *)orbit = *(float *)(player + 316);
        *(int *)(orbit + 8) = *(int *)(player + 312);
        *(float *)(target + 48) = vaFastCosf_Metropolis(*(float *)orbit);
        *(float *)(target + 52) = vaFastSinf_Metropolis(*(float *)orbit);
        *(float *)(target + 56) = 0.f;
    } else {
        storeLoadedDifferenceXYZ((float *)(p + 112),
            (float *)(*(u8 **)(player + 312) + 16), (float *)(camera + 48));
        *(float *)(target + 56) = 0.f;
        *(float *)(target + 60) = 0.f;
        vecNormalizeToLength_Metropolis((float *)(p + 112), (float *)(p + 112), 1.f);
        *(float *)orbit = vaFastArcTan_Metropolis(*(float *)(target + 48), *(float *)(target + 52));
        *(int *)(orbit + 8) = *(int *)(player + 312);
    }

    view[675] = 2;
    *(short *)(view + 672) = 1;
    {
        u8 *updatedView = D_24A040[*(int *)(camera + 148)].bytes;
        *(int *)(updatedView + 804) = 60;
    }
}
