// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"
#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern float D_00249FC0[];
extern u8 *D_00292FD8[];
extern float vaFastArcTan_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float randomSignedFloatRange_Metropolis(float, float);
/* EE float arguments occupy their own register sequence. */
extern u8 *spawnStaged(float *, float, float, float, float, int, float *, unsigned, int)
    __asm__("vaPartType17SpawnStagedAlphaVelocity_Metropolis");
extern float angleAddWrapPi_Metropolis(float, float);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern u8 *vaPartType2cSpawnFadeScaleLifetime_Metropolis(float *, float *, int, int, int, int, float, float, float, float, float);

void effectOClass1b3aRandomizeParticleVector_Metropolis(float *origin)
{
    Vector delta, velocity, axis, pos;
    UyaQuadword view;
    float angle;
    int i;
    register unsigned color __asm__("$20") = 0x7fff8040;
    int mode = 68;

    __asm__ ("lqc2 %0,%1" : "=j"(view) : "m"(D_00249FC0[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(view) : "j"(loadVector(origin)));
    storeVector(delta, view);
    angle = vaFastArcTan_Metropolis(delta[0], delta[1]);

    for (i = 0; i < 20; ++i) {
        float speed = -(randomFloatRange_Metropolis(0.2f, 3.0f) * (1.0f / 60.0f));
        float size, pitch, yaw;
        int step;
        u8 *part, *state;

        clearQuadword(axis);
        axis[2] = -1.0f;
        vecScale_Metropolis(velocity, axis, speed);
        step = (int)randomSignedFloatRange_Metropolis(1.0f, 2.0f);
        size = randomFloatRange_Metropolis(0.3f, 0.75f) * 210000.0f;
        pos[0] = origin[0] + randomSignedFloatRange_Metropolis(0.0f, 0.2f);
        pos[1] = origin[1] + randomSignedFloatRange_Metropolis(0.0f, 0.2f);
        pos[2] = origin[2] + randomSignedFloatRange_Metropolis(0.0f, 0.2f);

        part = spawnStaged(pos, 0.0f, 1.0f, 1.01f, size, step, velocity, 0x7f202020, 0);
        if (part) {
            state = part + 32;
            *(short *)(part + 10) = 90;
            part[3] = mode;
            part[9] = mode;
            *(float *)(state + 28) = 5.0f;
            *(int *)(state + 4) = 3;
            state[10] = 48;
            state[11] = part[10];
        }

        speed = randomFloatRange_Metropolis(1.0f, 2.0f);
        pitch = randomFloatRange_Metropolis(0.0f, 1.39626336f);
        yaw = angleAddWrapPi_Metropolis(angle, randomSignedFloatRange_Metropolis(0.0f, 1.39626336f));
        vecFromSphericalAngles_Metropolis(velocity, speed * (1.0f / 60.0f), yaw, pitch);
        pos[0] = origin[0] + randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        pos[1] = origin[1] + randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        pos[2] = origin[2] + randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        size = randomFloatRange_Metropolis(0.25f, 0.7f) * 210000.0f;

        part = vaPartType2cSpawnFadeScaleLifetime_Metropolis(pos, velocity, 30, 127, color, step,
                                                             size, 500.0f, 1.0f, 0.0f, 0.0f);
        if (part)
            part[2] = D_00292FD8[97][6];
    }
}
