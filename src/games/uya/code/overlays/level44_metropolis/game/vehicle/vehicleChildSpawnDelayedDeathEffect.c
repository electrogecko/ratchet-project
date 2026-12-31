// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[744];
    int death;
} Vehicle;

typedef struct {
    Vector pad, position;
    char pad1[156];
    u8 type;
} Moby;

extern int D_001A5E50[];
extern float randomFloatRange_Metropolis(float, float);
extern u8 *vaPartType17SpawnStagedAlphaVelocity_Metropolis(const UyaQuadword *, int, const UyaQuadword *, unsigned, int, float, float, float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);

void vehicleChildSpawnDelayedDeathEffect_Metropolis(Vehicle *vehicle, Moby *moby)
{
    Vector velocity, position;
    u8 *part, *state;

    if (moby->type != 9 || vehicle->death - 100 < D_001A5E50[74])
        return;

    clearQuadword(velocity);
    *(UyaQuadword *)position = *(UyaQuadword *)moby->position;
    position[2] += 0.75f;
    velocity[2] += (randomFloatRange_Metropolis(0.0f, 1.25f) + 0.25f) * (1.0f / 60.0f);
    part = vaPartType17SpawnStagedAlphaVelocity_Metropolis(
        (UyaQuadword *)position, 1, (UyaQuadword *)velocity, 0x101010, 0,
        0.0f, 1.0f, 1.01f, 210000.0f);

    if (part) {
        part[3] = 68;
        *(short *)(part + 10) = randomIntRangeInclusive_Metropolis(60, 160);
        part[9] = 100;
        state = part + 32;
        *(float *)(state + 28) = randomIntRangeInclusive_Metropolis(1, 10);
        *(int *)(state + 4) = 3;
        state[10] = 127;
        state[11] = part[10];
    }
}
