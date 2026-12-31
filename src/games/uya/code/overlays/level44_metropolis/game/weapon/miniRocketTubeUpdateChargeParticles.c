// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 pad1[18];
    short range;
    u8 pad2[136], charge, pad3[3];
    Vector right, forward;
} Moby;

extern int vaFastDecTimeByte_Metropolis(u8 *);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntMod_Metropolis(int);
/* The EE ABI assigns floating-point arguments separately from the integers. */
extern u8 *spawnCharge(const UyaQuadword *, float, float, float, int, const UyaQuadword *, float, unsigned, int)
    __asm__("vaPartType17SpawnStagedAlphaVelocity_Metropolis");

void miniRocketTubeUpdateChargeParticles_Metropolis(Moby *obj)
{
    Vector pos, offset, velocity;
    int i, j, step, ticks;
    float size;
    u8 *part, *state;
    u8 *first, *firstState;

    if (!obj->charge)
        return;
    vaFastDecTimeByte_Metropolis(&obj->charge);
    vecScale_Metropolis(pos, obj->forward, 0.1f);
    addLoadedOffset(pos, pos, obj->pos);
    vecScale_Metropolis(offset, obj->right, 0.275f);
    storeLoadedSumXYZ(pos, pos, offset);
    vecScale_Metropolis(velocity, obj->forward, 0.100000009f);

    for (i = 0; i < 4; ++i) {
        step = randomIntMod_Metropolis(16);
        if (randomIntMod_Metropolis(2))
            step = -step;

        first = spawnCharge((UyaQuadword *)pos, 0.04f, 1.0f, 0.9f, step,
                            (UyaQuadword *)velocity, 52500.0f, 0x7f204080, 0);
        if (first) {
            firstState = first + 32;
            *(short *)(first + 10) = 8;
            first[9] = ((obj->range >> 5) << 4) + 4;
            *(int *)(firstState + 4) = 2;
            firstState[10] = 127;
            firstState[11] = first[10];
        }
    }

    step = 16;
    ticks = 2;
    size = 15750.0009765625f;
    for (j = 0; j < 3; ++j) {
        part = spawnCharge((UyaQuadword *)pos, 0.02f, 1.0f, 1.0f, step,
                            (UyaQuadword *)velocity, size, 0x7fffffff, 0);
        if (part) {
            state = part + 32;
            part[9] = ((obj->range >> 5) << 4) + 4;
            *(short *)(part + 10) = ticks;
            part[8] = randomIntMod_Metropolis(255);
            *(int *)(state + 4) = 2;
            state[10] = 127;
            state[11] = part[10];
        }
        step = -step;
        ticks *= 2;
        size -= 3150.0f;
    }
}
