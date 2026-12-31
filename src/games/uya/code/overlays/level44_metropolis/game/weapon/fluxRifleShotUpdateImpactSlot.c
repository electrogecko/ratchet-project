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
extern int vaFastDecTimeShort_Metropolis(short *);
extern float vecDistance_Metropolis(const float *, const float *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void func_00452238(float *, const float *, float);

int fluxRifleShotUpdateImpactSlot_Metropolis(Moby *moby)
{
    Vector offset;
    Shot *shot = moby->shot;
    Slot *slot = &D_00389B20[shot->index];
    float distance, remaining;

    if (!slot->active)
        return 0;
    if (vaFastDecTimeShort_Metropolis(&slot->timer)) {
        slot->active = 0;
        return 0;
    }

    *(UyaQuadword *)slot->prior = *(UyaQuadword *)moby->pos;
    distance = vecDistance_Metropolis(slot->start, slot->prior);
    remaining = vecDistance_Metropolis(slot->start, slot->end);
    if (remaining > distance) {
        *(UyaQuadword *)slot->end = *(UyaQuadword *)moby->pos;
        remaining = 0.0f;
    } else {
        remaining = distance - remaining;
    }

    slot->a += 0.05f;
    if (slot->a >= 4.0f)
        slot->a -= 4.0f;
    slot->b += 0.075f;
    if (slot->b >= 4.0f)
        slot->b -= 4.0f;

    vecNormalizeToLength_Metropolis(offset, shot->direction, 0.26666668f);
    func_00452238(offset, offset, distance);
    storeLoadedSumXYZ(slot->start, slot->start, offset);
    func_00452238(offset, offset, remaining);
    storeLoadedSumXYZ(slot->end, slot->end, offset);
    return 1;
}
