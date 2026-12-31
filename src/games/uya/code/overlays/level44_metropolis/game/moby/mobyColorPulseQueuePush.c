// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[168];
    unsigned char slot;
} Moby;
typedef struct {
    Vector pos, dir;
    int color, flags;
    unsigned char age, pad[3];
    float strength;
    int moving;
    float initial;
    Moby *owner;
    int state;
} Pulse;
typedef struct {
    int pad[5], next;
} Queue;

extern Queue D_0025BA00;
extern Pulse D_0025FC80[64];
extern float vecLength_Metropolis(float *);

void mobyColorPulseQueuePush_Metropolis(Moby *m, int color, int flags, float *pos, float *dir, float strength)
{
    int index = D_0025BA00.next;
    int prior = 0;
    Pulse *pulse;

    if (m->slot != 255) {
        Pulse *old = &D_0025FC80[m->slot];
        if (old->owner == m) {
            if (strength < old->strength) {
                old->flags |= flags;
                return;
            }
            prior = old->flags;
        }
    }

    pulse = &D_0025FC80[index];
    pulse->flags = flags | prior;
    pulse->color = color;
    pulse->age = 0;
    pulse->owner = m;
    pulse->strength = strength;
    pulse->initial = strength;
    pulse->state = 0;
    if (vecLength_Metropolis(dir) > 0.0001f)
        pulse->moving = 1;
    else
        pulse->moving = 0;
    *(UyaQuadword *)D_0025FC80[index].pos = *(UyaQuadword *)pos;
    *(UyaQuadword *)D_0025FC80[index].dir = *(UyaQuadword *)dir;
    m->slot = index;
    D_0025BA00.next = (index + 1) & 63;
}
