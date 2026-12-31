// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB6D0 D_001DB6D4

#include "metropolis_quadword.h"

typedef unsigned char u8;

typedef struct {
    u8 pad[16];
    float pos[4];
    u8 state, spare[3];
    u8 *model;
    u8 gap[8], updateDist, unused;
    short drawDist;
    unsigned short flags;
    u8 gap2[44], split;
    u8 gap3[5];
    u8 *data;
    u8 gap4[44];
    int collision;
    u8 gap5[14];
    short type;
    u8 gap6[76];
    float yaw;
} Moby;

typedef struct {
    u8 pad[48];
    float health;
    short maxHealth;
    u8 gap[8], ready, spare;
    float scale;
    u8 gap2[44];
    float tuning[5];
    u8 gap3[24];
    float acceleration, turn, speed;
    int pad1, index;
    u8 gap4[176];
    u8 pulse[10], gap5[2];
    short start, end;
    u8 mode, gap6[31];
    float x, y, pad2, blend;
    u8 gap7[8], enabled, gap8[46], active;
    int pad3, handle;
    u8 gap9[152];
    float yaw;
    u8 gap10[8];
    int sequence, timer, pad4[2], state, seed;
    u8 gap11[196];
    UyaQuadword origin;
} Actor;

extern float D_001DB6D0, D_001DB6D4;
extern int func_0047CB88(Moby *);
extern void mobyAttitudeSetControllerTuning_Metropolis(int, float, float, float, float);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void effect109dBlendAnimIfChanged_Metropolis(Moby *, int, int, int);

int effect109dInitRuntimeState_Metropolis(Moby *obj)
{
    float accel, speed;
    register float yaw __asm__("$f7");
    Actor *p = (Actor *)obj->data;

    p->origin = *(UyaQuadword *)obj->pos;
    p->state = 0;
    p->seed = func_0047CB88(obj);
    p->mode = 28;
    p->enabled = 3;
    p->x = 0.5f;
    p->y = 0.5f;
    p->blend = 0.15f;
    p->active = 1;
    p->handle = -1;

    if (!p->maxHealth) {
        p->maxHealth = 5;
        p->health = 5.0f;
    }
    p->ready = 1;
    p->scale = 0.2f;

    yaw = obj->yaw;
    p->pulse[7] = 128;
    p->pulse[8] = 0;
    p->pulse[9] = 0;
    /* Keep yaw live in f7 across the pulse reset and before the tuning loads. */
    __asm__ ("" : "+f"(yaw) : : "memory");

    accel = D_001DB6D0 * 0.000277777785f;
    speed = D_001DB6D4 * (1.0f / 60.0f);
    p->yaw = yaw;
    p->tuning[0] = 0.6f;
    p->tuning[1] = 0.3f;
    p->tuning[2] = 1.0f;
    p->tuning[3] = 1.0f;
    p->tuning[4] = 1.39626336f;
    p->turn = 0.34906584f;
    p->acceleration = 0.00272222236f;
    p->speed = 0.0333333333f;
    p->index = -1;
    p->start = 4;
    p->end = 15;
    mobyAttitudeSetControllerTuning_Metropolis((int)obj, accel, speed, 0.00698131742f, 0.209439531f);

    obj->updateDist = 255;
    obj->drawDist = 255;
    p->timer = 0;
    p->sequence = 0x10001;
    mobySetStateAndRememberPrevious_Metropolis(obj, 1, 0);
    effect109dBlendAnimIfChanged_Metropolis(obj, 0, 0, 0);
    return 0;
}
