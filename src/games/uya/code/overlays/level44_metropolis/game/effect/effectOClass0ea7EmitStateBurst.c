// shelf-compile-profile: g8_opt_stack_vu0_stateburst_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

extern Vector D_00249FC0;
extern u8 *D_00292FD8[], *D_0029315C[], *D_00293144[], *D_00293148[];
extern float D_00242AB0;
extern float vaFastArcTan_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(float *, float *, int, unsigned, int, int, int, int, float, float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern u8 *vaPartType5aSpawnRandomTickLifetime_Metropolis(float *, float *, int, float);
extern u8 *vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(float *, int, unsigned, int, int, float *, int, int, int, int, float, float);

void effectOClass0ea7EmitStateBurst_Metropolis(
    float *pos, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, float size)
{
    Vector eye;
    Vector velocity;
    int i;
    register int ring __asm__("$20");
    u8 *part;
    register u8 *spark __asm__("$4");
    float yaw;

    storeLoadedDifferenceXYZ(eye, D_00249FC0, pos);
    yaw = vaFastArcTan_Metropolis(eye[0], eye[1]);

    /* Each direction produces two sparks with opposite rotation. */
    for (ring = 5; ring >= 0; ring--) {
        int step = (int)randomSignedFloatRange_Metropolis(2.f, 5.f);
        float scale = randomFloatRange_Metropolis(.6f, 1.f) * .3f;
        register float speed __asm__("$f21") = randomFloatRange_Metropolis(9.f, 12.f) * .3f;
        float angle = angleAddWrapPi_Metropolis(yaw, randomSignedFloatRange_Metropolis(0.f, 1.39626336f));

        speed *= 1.f / 60.f;
        velocity[0] = vaFastCosf_Metropolis(angle) * speed;
        velocity[1] = vaFastSinf_Metropolis(angle) * speed;
        velocity[2] = 0.f;
        speed = randomFloatRange_Metropolis(0.f, 12.f) * .3f;
        velocity[2] = speed * (1.f / 60.f);

        vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(pos, velocity,
            randomIntRangeInclusive_Metropolis(30, 50), b, step, 127, 127, 1,
            scale * 210000.f, 630.f, .00405555591f);
        step = -(step * 2);
        spark = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(pos, velocity,
            randomIntRangeInclusive_Metropolis(30, 50), b, step, 48, 48, 0,
            scale * 6.f * 210000.f, 1260.f, .00405555591f);
        if (spark)
            spark[2] = D_00292FD8[53][0];
    }

    /* The second group accumulates jitter from a camera-facing vector. */
    storeLoadedDifferenceXYZ(velocity, D_00249FC0, pos);
    vecNormalizeToLength_Metropolis(velocity, velocity, randomFloatRange_Metropolis(.05f, .1f));
    for (i = 5; i >= 0; i--) {
        velocity[0] += randomFloatRange_Metropolis(-.03f, .03f);
        velocity[1] += randomFloatRange_Metropolis(-.03f, .03f);
        velocity[2] += randomFloatRange_Metropolis(0.f, .03f);
        vaPartType5aSpawnRandomTickLifetime_Metropolis(pos, velocity,
            randomIntRangeInclusive_Metropolis(25, 40), .00405555591f);
    }

    vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(pos, 40, c, 2, 4, &D_00242AB0, 0, 1, 6, 1, .1f, .85f);
    part = vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(pos, 30, d, 2, 0, &D_00242AB0, 0, 0, 6, 1, .4f, 1.75f);
    if (part)
        part[2] = D_0029315C[0][2];
    vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(pos, 40, e, 0, 2, &D_00242AB0, 0, 4, 6, 1, .15f, 1.35f);
    part = vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(pos, 27, a, 2, 0, &D_00242AB0, 3, 0, 6, 1, .5f, size);
    if (part)
        part[2] = D_00293144[0][2];
    part = vaPartType5cSpawnTwoPhaseScaleFade_Metropolis(pos, 27, a, 1, -2, &D_00242AB0, 3, 4, 6, 1, .3f, size - .5f);
    if (part)
        part[2] = D_00293148[0][4];
}
