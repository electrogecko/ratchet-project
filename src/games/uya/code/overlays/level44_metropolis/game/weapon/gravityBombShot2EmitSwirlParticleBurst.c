// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB06C D_001DB070 D_001DB074 D_001DB078 D_001DB07C D_001DB080 D_001DB084 D_001DB088 D_001DB08C D_001DB090 D_001DB094

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct { int a,b,c,d; } Palette;
extern int D_0024145C;
extern float D_001DB094, D_001DB06C, D_001DB090, D_001DB070, D_001DB074;
extern int D_001DB078, D_001DB07C, D_001DB080, D_001DB084, D_001DB088, D_001DB08C;
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *sharedParticle1a50Create_Metropolis(const float *, const float *, int, int, int, int, Palette *, int, int, int, float, float);

void gravityBombShot2EmitSwirlParticleBurst_Metropolis(u8 *obj, const float *position)
{
    Vec velocity, origin;
    Palette colors;
    int color = 0;
    float speed, angle, elevation;
    int variant, duration;
    u8 *part;

    *(UyaQuadword *)origin = *(const UyaQuadword *)position;
    speed = randomFloatRange_Metropolis(D_001DB094 * 0.4f, D_001DB094) * (1.0f / 60.0f) * D_001DB06C;
    angle = randomAngleRadians_Metropolis();
    elevation = randomFloatRange_Metropolis(0.436332315f, 0.785398163f);
    vecFromSphericalAngles_Metropolis(velocity, speed, angle, elevation);
    vecTransformByMatrix3_Metropolis(velocity, velocity, obj + 192);
    switch (D_0024145C) {
    case 32:
        color = randomIntMod_Metropolis(3) ? 0x96b3b4 : 0x699a9c;
        break;
    case 41:
        color = randomIntMod_Metropolis(3) ? 0x605129 : 0x5a523e;
        break;
    case 42:
        color = randomIntMod_Metropolis(3) ? D_001DB08C : D_001DB088;
        break;
    }
    {
        Palette p;
        p.a = D_001DB078;
        p.b = D_001DB07C;
        p.d = D_001DB084;
        p.c = D_001DB080;
        colors = p;
    }

    variant = !randomIntMod_Metropolis(3);
    duration = randomIntRangeInclusive_Metropolis(120, 150);
    part = sharedParticle1a50Create_Metropolis(origin, velocity, duration, variant, 1,
        color, &colors, 0, 40, 60, 1.0f, D_001DB090);
    if (part) {
        float size = randomFloatRange_Metropolis(D_001DB070, D_001DB074);
        *(float *)(part + 44) = *(float *)(*(u8 **)(part + 36) + 36) * size;
    }
}
