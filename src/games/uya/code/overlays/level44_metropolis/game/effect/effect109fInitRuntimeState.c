// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;

typedef struct {
    u8 pad[16];
    float pos[4];
    u8 state, spare[3];
    u8 *pClass;
    u8 gap[8], updateDist, unused;
    short drawDist;
    unsigned short modeBits;
    u8 gap2[44], split;
    u8 gap3[5];
    u8 *data;
    u8 gap4[44];
    int collision;
    u8 gap5[14];
    short oClass;
    u8 gap6[76];
    float yaw;
} Moby;

typedef struct {
    u8 pad[48];
    float health;
    short maxHealth;
    u8 gap[10];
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
    u8 gap9[96];
    union { UyaQuadword q; float f[4]; } origin;
    u8 gap10[32];
    Moby *child;
    int pad4;
    float height;
    u8 gap11[12];
    float yaw;
    int pad5[2], sequence, timer, pad6[2], state, seed;
    u8 gap12[148];
    int target;
} Actor;

extern int *D_002412A0;
extern int func_0047CB88(Moby *);
extern void mobyAttitudeSetControllerTuning_Metropolis(Moby *, float, float, float, float);
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySpawnInitFromSource_Metropolis(Moby *, Moby *);
extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void effect109fSyncPairAnimation_Metropolis(Moby *, int, int, int);
extern void effect109fEmitReleaseParticleBurst_Metropolis(float *);

int effect109fInitRuntimeState_Metropolis(Moby *obj)
{
    Actor *p = (Actor *)obj->data;

    /* The original copies all four lanes, then refreshes xyz. */
    p->origin.q = *(UyaQuadword *)obj->pos;
    p->origin.f[0] = obj->pos[0];
    p->origin.f[1] = obj->pos[1];
    p->origin.f[2] = obj->pos[2];
    p->state = 0;
    p->seed = func_0047CB88(obj);

    p->mode = 4;
    p->enabled = 1;
    p->x = .5f;
    p->y = .5f;
    p->blend = .15f;
    p->active = 1;
    p->handle = -1;
    p->pulse[7] = 128;
    p->pulse[8] = 0;
    p->pulse[9] = 0;
    p->start = 4;
    p->end = 15;

    if (!p->maxHealth) {
        p->maxHealth = 20;
        p->health = 20.f;
    }
    p->scale = 2.f;
    p->yaw = obj->yaw;
    p->tuning[0] = .7f;
    p->tuning[1] = .5f;
    p->tuning[2] = 1.f;
    p->tuning[3] = 1.f;
    p->tuning[4] = 1.9f;
    p->turn = .34906584f;
    p->acceleration = .00272222236f;
    p->index = -1;
    p->speed = .05f;
    mobyAttitudeSetControllerTuning_Metropolis(obj, .00166666671f, .100000009f, .00698131742f, .418879062f);

    obj->updateDist = 255;
    obj->drawDist = 255;

    if (!p->child || p->child->oClass != 0x109e ||
        p->child->state == 254 || p->child->state == 255) {
        p->child = vaMobyCreateFunc_Metropolis(0x109e, 128);
        mobySpawnInitFromSource_Metropolis(p->child, obj);
    }
    mobyGetJointWorldPosition_Metropolis(obj, 0, p->child->pos);
    if (*D_002412A0 >= 2) {
        obj->split = 1;
        p->child->split = 1;
    }

    p->child->updateDist = 255;
    p->child->drawDist = 255;
    p->timer = 0;
    p->sequence = 0x10001;
    p->target = -1;
    mobySetStateAndRememberPrevious_Metropolis(obj, 1, 0);
    effect109fSyncPairAnimation_Metropolis(obj, 0, 0, 0);

    p->height = -10.f;
    obj->modeBits &= 0xffbe;
    obj->modeBits |= *(unsigned short *)(obj->pClass + 68) & 0x1000;
    obj->collision = *(int *)(obj->pClass + 16);
    if (p->child) {
        p->child->modeBits &= 0xffbe;
        p->child->modeBits |= *(unsigned short *)(p->child->pClass + 68) & 0x1000;
        p->child->collision = *(int *)(p->child->pClass + 16);
    }

    effect109fEmitReleaseParticleBurst_Metropolis(obj->pos);
    return 0;
}
