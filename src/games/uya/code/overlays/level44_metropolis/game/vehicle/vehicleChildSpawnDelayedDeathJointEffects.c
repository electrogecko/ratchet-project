// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAB00 D_001DAB04 D_001DAB08

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[744];
    int death;
} Vehicle;

typedef struct {
    char pad[188];
    u8 type;
} Moby;

extern int D_001A5F78[];
extern float D_001DAB00, D_001DAB04, D_001DAB08;
extern int randomIntMod_Metropolis(int);
extern float randomFloatRange_Metropolis(float, float);
extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
/* The EE passes integer and float arguments in separate register banks. */
extern void emitJointSpray(float *, float *, float, float, int, int, int, int, int, int, float)
    __asm__("weaponImpactBurstEmitDebrisSpray_Metropolis");
extern void sharedEffectBurstCreate_Metropolis(float *, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int, int, int,
    float, float, float, float);

void vehicleChildSpawnDelayedDeathJointEffects_Metropolis(Vehicle *vehicle, Moby *moby, int count, int *joints)
{
    Vector pos, velocity, temp;
    int i, chosen;

    if (moby->type != 9 || vehicle->death - 100 < D_001A5F78[0])
        return;

    if (randomIntMod_Metropolis(15) == 0)
        chosen = randomIntMod_Metropolis(count);
    else
        chosen = -1;

    *(UyaQuadword *)temp = 0;
    temp[2] = D_001DAB08 * (1.0f / 60.0f);
    *(UyaQuadword *)velocity = *(UyaQuadword *)temp;

    for (i = 0; i < 3; ++i) {
        float speed = randomFloatRange_Metropolis(D_001DAB00, D_001DAB00 + 0.3f);

        mobyGetJointWorldPosition_Metropolis(moby, joints[i], pos);
        emitJointSpray(pos, velocity, -100000.0f, speed, 10, 2, 0, 2, 64, 0, D_001DAB04);
        emitJointSpray(pos, velocity, -100000.0f, speed, 20, 2, 0, 2, 64, 0, D_001DAB04);

        if (chosen == i)
            sharedEffectBurstCreate_Metropolis(pos, 0, 5, 0, 5, 10, 0, 0,
                0, 1, 0, 0, 0, 0, 0x1010000, 0,
                0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
                0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0.5f, 0.f, 0.f, 2.f);
    }
}
