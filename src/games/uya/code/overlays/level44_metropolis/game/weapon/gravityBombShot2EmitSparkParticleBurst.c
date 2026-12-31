// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern int D_0024145C;
extern u8 *D_292FD8[];
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(const UyaQuadword *, const float *, int, unsigned, int, int, int, int, float, float, float);

void gravityBombShot2EmitSparkParticleBurst_Metropolis(u8 *obj, const UyaQuadword *position)
{
    Vec velocity;
    int dark = 0x605129;
    int n = 4;

    do {
        float speed = randomFloatRange_Metropolis(7.5f, 15.0f) * (1.0f / 60.0f);
        float angle = randomAngleRadians_Metropolis();
        float elevation = randomFloatRange_Metropolis(0.436332315f, 1.39626336f);
        float size;
        int color, duration;
        u8 *part;

        vecFromSphericalAngles_Metropolis(velocity, speed, angle, elevation);
        vecTransformByMatrix3_Metropolis(velocity, velocity, obj + 192);
        size = randomFloatRange_Metropolis(0.06f, 0.22f);
        color = randomIntMod_Metropolis(3) ? dark : 0x5a523e;

        switch (D_0024145C) {
        case 32:
            color = randomIntMod_Metropolis(3) ? 0x364e4e : 0x688383;
            break;
        case 41:
            color = randomIntMod_Metropolis(3) ? dark : 0x5a523e;
            break;
        case 42:
            color = randomIntMod_Metropolis(3) ? 0x263438 : 0x273538;
            break;
        }

        duration = randomIntRangeInclusive_Metropolis(90, 150);
        part = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(position, velocity, duration, color, -2, 127, 127, 0,
            size * 210000.0f, size * 210000.0f, 0.00433333358f);
        if (part) {
            part[2] = D_292FD8[97][10 + randomIntMod_Metropolis(3)];
            part[3] = 68;
        }
    } while (--n >= 0);
}
