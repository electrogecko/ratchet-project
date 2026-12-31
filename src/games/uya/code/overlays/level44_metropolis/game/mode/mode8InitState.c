// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DD974

#include "metropolis_quadword.h"

typedef struct {
    char pad, active;
    char reserved[62];
    int state;
    char tail[12];
} Slot;

typedef struct {
    char pad[52];
    volatile unsigned short flags;
    char tail[98];
    volatile int field;
} Moby;

extern Slot D_002BF080[64];
extern int D_002C0480[32][4], D_002C0BA0[128][8], D_002C0A90[65], D_002C0680[257];
extern Moby *D_002491F8;
extern int D_00249200, D_001DD974;

void mode8RefreshTrackedMobies_Metropolis(void);
Moby *effectOClass03efCreate_Metropolis(float *, int);

void mode8InitState_Metropolis(void)
{
    Slot *slot;
    int i;
    int empty;
    float pos[4] __attribute__((aligned(16)));

    slot = D_002BF080;
    do {
        slot->active = 0;
        slot->state = 0;
        slot++;
    } while ((int)slot < (int)(D_002BF080 + 64));

    for (i = 31; i >= 0; i--)
        D_002C0480[i][1] = 0;
    for (i = 127; i >= 0; i--)
        D_002C0BA0[i][7] = 0;

    empty = -1;
    for (i = 63; i >= 0; i--)
        D_002C0A90[i] = empty;
    D_002C0A90[64] = 0;
    D_002C0680[256] = 0;

    *(UyaQuadword *)pos = 0;
    pos[0] = 5.0f;
    pos[1] = 5.0f;
    pos[2] = 5.0f;
    pos[3] = 1.0f;

    D_002491F8 = effectOClass03efCreate_Metropolis(pos, 0);
    D_002491F8->field = 0;
    D_002491F8->flags |= 2;

    D_00249200 = 0;
    D_001DD974 = 0;
    mode8RefreshTrackedMobies_Metropolis();
}
