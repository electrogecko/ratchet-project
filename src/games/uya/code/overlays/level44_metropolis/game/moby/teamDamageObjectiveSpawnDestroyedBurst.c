// shelf-compile-profile: g8_opt_stack_vu0_fpu2_debris_ps2eeas
// shelf-hoist-only: D_001DC304 D_001DC310

#include "metropolis_vector.h"

typedef unsigned char u8;
extern float D_00249FC0[4];
extern float D_00242AB0[2];
extern u8 D_001FE1A0[];
extern float D_001DC304;
extern int D_001DC310;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void effectEmitImpactBurst_Metropolis(u8 *, int, float *, int,
        float, float, float, float, float, float, int, int, int, int, int, int, float, float);
extern void teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(u8 *, float, float, float, float, int, int, int);
extern void sharedEffectBurstCreate_Metropolis(float, float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float);
extern void soundStopHandle_Metropolis(int);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);

void teamDamageObjectiveSpawnDestroyedBurst_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);
    float direction[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float scale;
    int i;
    int handle;

    {
        UyaQuadword delta;
        __asm__ ("lqc2 %0,%1" : "=j"(delta) : "m"(D_00249FC0[0]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector((float *)(obj + 16))));
        storeVector(direction, delta);
    }
    vecNormalizeToLength_Metropolis(direction, direction, 1.0f);
    effectEmitImpactBurst_Metropolis(obj, 255, D_00242AB0, 255,
        3.f, 6.f, 5.f, 8.f, -1.f, -1.f, 180, 0, 0, 35, 0, 3, 1.f, 1.f);

    scale = *(float *)(obj + 44) / *(float *)(*(u8 **)(obj + 36) + 36);
    for (i = 0; i < D_001DC310; i++)
        teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(obj,
            D_001DC304 + scale * 1.5f, scale * 1.5f, scale, scale, 5, 50, 2);

    point[0] = ((float *)obj)[0] * (1.f / 1024);
    point[1] = ((float *)obj)[1] * (1.f / 1024);
    point[2] = ((float *)obj)[2] * (1.f / 1024);
    point[3] = 0;
    sharedEffectBurstCreate_Metropolis(2.5f, point, 0, 25, 20, 20, 20, 45, 2,
        1, 1, 1, 0, 1, 0, 0x1010000, 0,
        0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
        0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0.f, 0.f, 2.0f);

    handle = *(int *)(p + 148);
    if (handle != -1) {
        u8 *sound = (u8 *)(((unsigned int)handle << 7) + (unsigned int)D_001FE1A0);
        if (*(u8 **)(sound + 220) == obj && sound[208])
            soundStopHandle_Metropolis(handle);
    }

    *(int *)(p + 148) = -1;
    vaSoundMobyPlayFunc_Metropolis(0, 0, obj);
}
