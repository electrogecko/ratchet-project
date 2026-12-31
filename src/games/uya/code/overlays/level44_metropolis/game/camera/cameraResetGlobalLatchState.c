// shelf-compile-profile: g16_opt_stack_vu0_camconstants_ps2eeas_g16
// shelf-hoist-only: D_001DC4BC D_001DC4C0 D_001DC4B8 D_001DC4AC D_001DC4B0 D_001DC4B4

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x120
    /* 0x000 */ Vector origin;
    /* 0x010 */ char pad[64];
    /* 0x050 */ Vector point;
    /* 0x060 */ char gap[112];
    /* 0x0d0 */ float height;
    /* 0x0d4 */ int reset;
    /* 0x0d8 */ float step;
    /* 0x0dc */ int unused;
    /* 0x0e0 */ int mode;
    /* 0x0e4 */ unsigned char a;
    /* 0x0e5 */ unsigned char pad1;
    /* 0x0e6 */ short b;
    /* 0x0e8 */ char pad2[14];
    /* 0x0f6 */ unsigned char c;
    /* 0x0f7 */ unsigned char pad3;
    /* 0x0f8 */ unsigned char d;
    /* 0x0f9 */ unsigned char e;
    /* 0x0fa */ short f;
    /* 0x0fc */ float x;
    /* 0x100 */ float y;
    /* 0x104 */ float z;
    /* 0x108 */ float w;
    /* 0x10c */ unsigned short g;
    /* 0x10e */ unsigned char h;
    /* 0x10f */ unsigned char pad4;
    /* 0x110 */ int clear[4];
} Target;

typedef struct { // 0x60
    /* 0x000 */ Vector offset;
    /* 0x010 */ Vector saved;
    /* 0x020 */ int pad[3];
    /* 0x02c */ float distance;
    /* 0x030 */ float bias;
    /* 0x034 */ int r1;
    /* 0x038 */ int r2;
    /* 0x03c */ short a;
    /* 0x03e */ short b;
    /* 0x040 */ int skip;
    /* 0x044 */ int c;
    /* 0x048 */ float rate;
    /* 0x04c */ int unused;
    /* 0x050 */ int d;
    /* 0x054 */ float scale;
    /* 0x058 */ float limit;
} Follow;

typedef struct { // 0x3c
    /* 0x000 */ short frames;
    /* 0x002 */ short a;
    /* 0x004 */ float height;
    /* 0x008 */ float bias;
    /* 0x00c */ int b;
    /* 0x010 */ int c;
    /* 0x014 */ int d;
    /* 0x018 */ int e;
    /* 0x01c */ float step;
    /* 0x020 */ float rate;
    /* 0x024 */ float factor;
    /* 0x028 */ int x;
    /* 0x02c */ int y;
    /* 0x030 */ int z;
    /* 0x034 */ float angle;
    /* 0x038 */ float delta;
} Latch;

typedef struct { // 0x28
    /* 0x000 */ int a;
    /* 0x004 */ int b;
    /* 0x008 */ int c;
    /* 0x00c */ int d;
    /* 0x010 */ int e;
    /* 0x014 */ float angle;
    /* 0x018 */ float fov;
    /* 0x01c */ int x;
    /* 0x020 */ int y;
    /* 0x024 */ int z;
} Params;

typedef struct { // 0x14
    /* 0x000 */ int a;
    /* 0x004 */ short b;
    /* 0x006 */ short c;
    /* 0x008 */ float distance;
    /* 0x00c */ float factor;
    /* 0x010 */ int d;
} Range;

typedef struct { // 0x50
    /* 0x000 */ Vector pad;
    /* 0x010 */ Vector zero;
    /* 0x020 */ Vector pos;
    /* 0x030 */ float difference;
    /* 0x034 */ short time;
    /* 0x036 */ short a;
    /* 0x038 */ short b;
    /* 0x03a */ short active;
    /* 0x03c */ float x;
    /* 0x040 */ float y;
    /* 0x044 */ float z;
    /* 0x048 */ int mode;
    /* 0x04c */ short c;
    /* 0x04e */ short d;
} Tracking;

typedef struct { // 0x280
    /* 0x000 */ Vector pos;
    /* 0x010 */ short enabled;
    /* 0x012 */ short a;
    /* 0x014 */ short b;
    /* 0x016 */ short c;
    /* 0x018 */ char pad[8];
    /* 0x020 */ Latch latch;
    /* 0x060 */ Target target;
    /* 0x180 */ Follow follow;
    /* 0x1e0 */ Params params;
    /* 0x208 */ char gap[8];
    /* 0x210 */ Tracking tracking;
    /* 0x260 */ Range range;
} State;

typedef struct { // 0xa0
    /* 0x000 */ Vector pos;
    /* 0x010 */ Vector pad[2];
    /* 0x030 */ Vector eye;
    /* 0x040 */ Vector saved;
    /* 0x050 */ char gap[32];
    /* 0x070 */ State *state;
    /* 0x074 */ char gap2[9];
    /* 0x07d */ unsigned char mode;
    /* 0x07e */ short reset;
    /* 0x080 */ char gap3[20];
    /* 0x094 */ int index;
    /* 0x098 */ int flags;
} Camera;

typedef struct { // 0x88
    /* 0x000 */ char pad[134];
    /* 0x086 */ short type;
} Moby;

typedef struct { // 0x460
    /* 0x000 */ char pad[84];
    /* 0x054 */ Moby *moby;
    /* 0x058 */ char data[248];
    /* 0x150 */ union {
        char frame[784];
        struct {
            /* 0x000 */ char pad2[360];
            /* 0x168 */ float rate;
            /* 0x16c */ char gap[12];
            /* 0x178 */ float scale;
        } info;
    };
} Player;

extern Player D_0024A040[];
extern float D_00242508[4], D_00242518[4];
extern int D_00247EF8[4];
extern int D_001DC4BC, D_001DC4C0;
extern unsigned short D_001DC4B8;
extern float D_001DC4AC, D_001DC4B0, D_001DC4B4;
extern void cameraResetFollowTimerIfInactive_Metropolis(Camera *);
extern void cameraInitializeTrackingState_Metropolis(Camera *);
extern void cameraCommitCurrentTransform_Metropolis(int, int);
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);

void cameraResetGlobalLatchState_Metropolis(Camera *cam)
{
    Vector projection, planar;
    int index = cam->index;
    Player *player = &D_0024A040[index];
    char *saved = player->frame;
    Target *t = &cam->state->target;
    Follow *f;
    State *base;
    Latch *l;
    Params *p;
    Range *r;
    Tracking *tr;
    float *axis;

    cam->flags = 0;
    D_001DC4BC = 0;
    D_001DC4C0 = 0;
    *(UyaQuadword *)t->origin = *(UyaQuadword *)(player->frame + 64);
    t->height = 1.5f;
    t->mode = *(int *)(saved + 240);
    t->a = 0;
    t->d = 0;
    t->e = 0;
    t->c = 0;
    t->g = D_001DC4B8;
    t->h = 0;
    t->x = D_001DC4AC;
    t->y = t->w = D_001DC4B4;
    t->z = D_001DC4B0;
    t->b = 0;
    t->reset = 0;
    t->f = 0;
    t->unused = 0;
    t->step = .005f;
    t->clear[0] = 0;
    t->clear[1] = 0;
    t->clear[2] = 0;
    t->clear[3] = 0;

    f = &cam->state->follow;
    f->distance = 4.64f;
    f->bias = 2.f;
    f->rate = .003f;
    f->limit = 4.64f;
    f->scale = .003f;
    f->r1 = 0;
    f->r2 = 0;
    f->pad[2] = 0;
    f->pad[0] = 0;
    f->pad[1] = 0;
    f->a = 0;
    f->b = 0;
    f->c = 0;
    f->d = 0;

    base = cam->state;
    base->enabled = 1;
    base->a = 0;
    base->b = 0;
    base->c = 0;
    D_00242508[index] = .85f;

    l = &cam->state->latch;
    l->frames = 0;
    l->delta = .000290888216f;
    l->angle = .000290888216f;
    l->step = .005f;
    l->rate = .2f;
    l->c = 0;
    l->b = 0;
    l->a = 0;
    l->d = 0;
    l->e = 0;
    l->x = 0;
    l->y = 0;
    l->z = 0;

    p = &cam->state->params;
    p->a = 0;
    p->c = 0;
    p->b = 0;
    p->d = 0;
    p->e = 0;
    p->angle = D_00242518[index];
    p->fov = .52359879f;
    p->x = 0;
    p->y = 0;
    p->z = 0;

    r = &cam->state->range;
    r->a = 0;
    r->d = 0;
    r->b = 0;
    r->c = 0;
    r->distance = f->distance;
    r->factor = 6.f;

    tr = &cam->state->tracking;
    tr->time = 2000;
    tr->z = .1f;
    tr->x = 1.f;
    tr->y = 8.f;
    *(int *)&tr->difference = 0;
    tr->active = 0;
    tr->a = 0;
    tr->b = 0;
    tr->mode = D_00247EF8[index];
    tr->c = 0;
    tr->d = 0;
    clearQuadword(tr->zero);

    if (cam->mode == 2) {
        cameraResetFollowTimerIfInactive_Metropolis(cam);
        *(UyaQuadword *)cam->saved = *(UyaQuadword *)cam->pos;
        if (player->moby->type == 7 && !*(short *)(saved + 288))
            l->frames = 0;
        else {
            l->frames = 90;
            l->factor = 1.f / 90;
        }
    } else {
        cameraInitializeTrackingState_Metropolis(cam);
        cameraCommitCurrentTransform_Metropolis(index, 1);
    }

    /* Remove the component along the player axis before testing distance. */
    storeLoadedDifferenceXYZ(f->offset, cam->eye, t->point);
    axis = (float *)(saved + 128);
    *(UyaQuadword *)f->saved = *(UyaQuadword *)f->offset;
    *(UyaQuadword *)base->pos = *(UyaQuadword *)cam->eye;
    *(UyaQuadword *)tr->pos = *(UyaQuadword *)cam->eye;
    vecScale_Metropolis(projection, axis, vecDot3_Metropolis(f->offset, axis));
    storeLoadedDifferenceXYZ(planar, f->offset, projection);
    tr->difference = f->distance - vecLength_Metropolis(planar);
    if (tr->difference < -.1f)
        tr->active = 1;
    l->bias = f->bias;
    l->height = t->height;
    cam->reset = 0;

    if (player->moby && player->moby->type == 32) {
        (D_0024A040 + cam->index)->info.scale = .075f;
        D_0024A040[cam->index].info.rate = .075f;
    }
}
