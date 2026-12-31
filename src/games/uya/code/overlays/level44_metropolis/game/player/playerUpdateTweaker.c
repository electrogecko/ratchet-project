// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef struct {
    unsigned char pad, attached;
    char pad1[14];
    float quat[4], scale[4], pad2[4];
    float angle[4], velocity[4], target[4];
    char pad3[48];
    short joint, slot;
    float stiffness, damping, size;
} Tweaker;

extern void *playerGetTweakerMoby_Metropolis(void *, int);
extern void mobyDetachManipulator_Metropolis(void *, Tweaker *);
extern void springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void mobyAttachManipulator_Metropolis(void *, int, Tweaker *);
extern void quatFromEulerXYZ_Metropolis(float *, float *);

static inline float absolute(float x)
{
    __asm__ ("abs.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

void playerUpdateTweaker_Metropolis(void *player, Tweaker *t)
{
    void *moby = playerGetTweakerMoby_Metropolis(player, t->slot);

    if (!moby)
        return;

    if (t->target[0] == 0.0f && t->target[1] == 0.0f && t->target[2] == 0.0f &&
        t->size == 1.0f && absolute(t->angle[0]) < 0.005f &&
        absolute(t->angle[1]) < 0.005f && absolute(t->angle[2]) < 0.005f) {
        if (t->attached)
            mobyDetachManipulator_Metropolis(moby, t);
    } else {
        springAngleToTarget_Metropolis(&t->angle[0], &t->velocity[0], t->target[0], t->stiffness, t->damping, 0.0f, 2);
        springAngleToTarget_Metropolis(&t->angle[1], &t->velocity[1], t->target[1], t->stiffness, t->damping, 0.0f, 2);
        springAngleToTarget_Metropolis(&t->angle[2], &t->velocity[2], t->target[2], t->stiffness, t->damping, 0.0f, 2);

        if (!t->attached)
            mobyAttachManipulator_Metropolis(moby, t->joint, t);
        quatFromEulerXYZ_Metropolis(t->quat, t->angle);
        t->scale[0] = t->size;
        t->scale[1] = t->size;
        t->scale[2] = t->size;
    }

    clearQuadword(t->target);
    t->size = 1.0f;
}
