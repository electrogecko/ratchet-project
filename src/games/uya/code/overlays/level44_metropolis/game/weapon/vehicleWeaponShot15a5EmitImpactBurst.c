// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, float *, float);
extern void effectEmitDirectionalParticleBurst_Metropolis(u8 *, int, float *, int, int, int, int, int, int, int, int, int,
               float, float, float, float, float, float, float);

void vehicleWeaponShot15a5EmitImpactBurst_Metropolis(u8 *obj, int type, float *point, float radius, float speed)
{
    Vec bounds, result;
    register int sentinel __asm__("$8");
    int count, extra;
    int layers;

    if (!point)
        point = (float *)(obj + 16);
    *(UyaQuadword *)bounds = *(UyaQuadword *)point;
    bounds[3] = radius;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(bounds, result, 128.0f) < 0)
        return;

    count = 10;
    layers = 3;
    extra = 9;
    if (result[0] > 64.0f) {
        count = 0;
        layers = 1;
        extra = 1;
    } else if (result[0] > 32.0f) {
        count = 5;
        extra = 1;
    }

    sentinel = -1;
    effectEmitDirectionalParticleBurst_Metropolis(obj, type, point, count, layers, extra, 0, 1, 1, sentinel, 0, 0x1010001,
       radius, speed, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
}
