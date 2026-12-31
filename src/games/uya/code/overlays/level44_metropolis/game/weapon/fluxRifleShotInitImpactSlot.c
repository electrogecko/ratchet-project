// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector direction;
    char pad[42];
    unsigned char index;
} Shot;

typedef struct {
    char pad[16];
    Vector pos;
    char pad2[72];
    Shot *shot;
} Moby;

typedef struct {
    Vector start, end, prior, axis, side;
    short active, timer;
    float a, b, step;
} Slot;

extern Slot D_00389B20[];
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vecCross_Metropolis(float *, const float *, const float *);

void fluxRifleShotInitImpactSlot_Metropolis(Moby *moby)
{
    int active;
    int timer;
    float step;
    Vector forward, up, right;
    Shot *shot = moby->shot;
    Slot *slot = &D_00389B20[shot->index];

    vecNormalizeToLength_Metropolis(forward, shot->direction, 1.0f);
    *(UyaQuadword *)up = 0;
    up[3] = up[2] = 1.0f;
    vecCross_Metropolis(right, forward, up);
    vecNormalizeToLength_Metropolis(right, right, 1.0f);
    vecCross_Metropolis(slot->side, right, forward);

    *(UyaQuadword *)slot->axis = *(UyaQuadword *)forward;
    *(UyaQuadword *)slot->start = *(UyaQuadword *)moby->pos;
    storeLoadedSumXYZ(slot->end, moby->pos, shot->direction);

    /* Keep the endpoint and its snapshot ordered with the activation fields. */
    timer = 40;
    step = 0.025f;
    active = 1;
    __asm__ ("" : "+r"(active) : "m"(*(UyaQuadword *)slot->end), "r"(timer), "f"(step));
    *(UyaQuadword *)slot->prior = *(UyaQuadword *)slot->end;
    slot->active = active;
    __asm__ ("" : "+r"(slot) : "m"(*(UyaQuadword *)slot->prior), "f"(step), "f"(1.0f));
    slot->timer = timer;
    slot->step = step;
    slot->b = 0.0f;
    slot->a = 0.0f;
}
