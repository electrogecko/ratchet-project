// shelf-compile-profile: g8_opt_stack_vu0_cameraloads_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { u8 bytes[1120]; } View;
extern View D_0024A0A0[];
extern Vector D_0025BA20[], D_0025BA30[];
extern float vecDot3_Metropolis(float *, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int cameraTryBuildFocusPair_Metropolis(float *, float);
extern int vaCollsphereFix_Metropolis(float *, float, int, int);
extern int vaCollExtraMobysSphereFix_Metropolis(float *, float, int);
extern int cameraAdjustDistanceSpring_Metropolis(u8 *, float *, int, int);

int cameraCheckDistanceCollision_Metropolis(u8 *camera)
{
    Vector point, delta, normal;
    int index = *(int *)(camera + 148);
    u8 *view = D_0024A0A0[index].bytes;
    u8 *p = *(u8 **)(camera + 112);
    u8 *follow = p + 96;
    u8 *spring = p + 384;
    u8 *settings = p + 528;
    float *eye = (float *)(camera + 48);
    u8 *current, *params;
    int mask, i, focus, hit, result;
    float radius;

    storeLoadedSumXYZ(point, (float *)(p + 176), (float *)spring);
    *(short *)(settings + 56) = 2;
    /* The camera pointer precedes its view record by 16 bytes. */
    current = *(u8 **)((unsigned)D_0024A0A0 + index * 1120 - 16);
    params = *(u8 **)(current + 112);
    mask = *(int *)(settings + 72);
    focus = 0;
    hit = 0;
    radius = *(float *)(params + 596) * *(float *)(params + 588) * (*(float *)(params + 592) - 1.f) + .35f;
    {
        register UyaQuadword target __asm__("vf2") = loadVector(point);
        UyaQuadword pos;
        __asm__ ("lqc2 %0,%1" : "=j"(pos) : "m"(*(UyaQuadword *)eye), "j"(target));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(pos) : "j"(target));
        storeVector(delta, pos);
    }

    if (vecDot3_Metropolis(delta, delta) > radius * radius && vaCollLineFix_Metropolis(eye, point, mask, 0, 0)) {
        float *surface = D_0025BA20[0];
        *(UyaQuadword *)point = *(UyaQuadword *)surface;
        vecNormalizeToLength_Metropolis(delta, surface + 8, .005f);
        storeSumXYZ(point, point, delta);
    }

    for (i = 0; i < 3; i++) {
        int collision = 0;

        if (cameraTryBuildFocusPair_Metropolis(point, radius))
            focus = 1;
        if (vaCollsphereFix_Metropolis(point, radius, mask, *(int *)(view + 196))) {
            collision = 1;
            hit = 1;
            *(UyaQuadword *)point = *(UyaQuadword *)D_0025BA30;
        }
        if (vaCollExtraMobysSphereFix_Metropolis(point, radius, 0)) {
            collision = 1;
            hit = 1;
            *(UyaQuadword *)point = *(UyaQuadword *)D_0025BA30;
        }
        if (!collision)
            break;
        if (*(short *)(settings + 56)) {
            float dot;
            {
                UyaQuadword surface, pos;
                __asm__ ("lqc2 %0,%1" : "=j"(surface) : "m"(D_0025BA20[0][0]));
                pos = loadVector(point);
                __asm__ ("vsub.xyz %0,%0,%1" : "+j"(surface) : "j"(pos));
                storeVector(normal, surface);
            }
            vecNormalizeToLength_Metropolis(normal, normal, 1.f);
            dot = vecDot3_Metropolis((float *)(view + 48), normal);
            if (dot > .75f)
                *(short *)(settings + 56) = 1;
            else if (dot < -.5f)
                *(short *)(settings + 56) = -1;
            else
                *(short *)(settings + 56) = 0;
        }
    }

    result = cameraAdjustDistanceSpring_Metropolis(camera, point, focus, hit);
    {
        register u8 *first __asm__("$3") = follow;
        register u8 *second __asm__("$5") = spring;
        UyaQuadword pos, offset;
        __asm__("" : "+r"(first), "+r"(second));
        pos = *(UyaQuadword *)(first + 80);
        offset = *(UyaQuadword *)second;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(offset));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(settings + 32)) : "j"(pos) : "memory");
    }
    {
        register int pending __asm__("$3") = 2;
        if (*(short *)(settings + 56) == pending)
            *(short *)(settings + 56) = 0;
    }
    return result;
}
