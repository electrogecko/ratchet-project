// shelf-compile-profile: g8_opt_stack_vehiclefields_ps2eeas_g8
// shelf-hoist-only: D_001DAAE8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x100
    /* 0x000 */ char pad[16];
    /* 0x010 */ Vector pos;
    /* 0x020 */ char gap[146];
    /* 0x0b2 */ unsigned short id;
    /* 0x0b4 */ char tail[60];
    /* 0x0f0 */ Vector angles;
} Moby;


typedef struct { // 0x28
    /* 0x000 */ char bytes[40];
} Callbacks;


typedef struct { // 0x340
    /* 0x000 */ unsigned int uid;
    /* 0x004 */ char pad[16];
    /* 0x014 */ void *ops;
    /* 0x018 */ char gap[8];
    /* 0x020 */ char motion[240];
    /* 0x110 */ Callbacks *callbacks;
    /* 0x114 */ char unused[220];
    /* 0x1f0 */ Vector initialPos;
    /* 0x200 */ Vector initialAngles;
    /* 0x210 */ Vector reserved[2];
    /* 0x230 */ Vector lastPos;
    /* 0x240 */ Vector lastAngles;
    /* 0x250 */ Vector prevPos;
    /* 0x260 */ Vector prevAngles;
    /* 0x270 */ Vector extra[2];
    /* 0x290 */ Vector pos;
    /* 0x2a0 */ Vector angles;
    /* 0x2b0 */ Vector speed;
    /* 0x2c0 */ Vector turn;
    /* 0x2d0 */ Moby *body;
    /* 0x2d4 */ char space[12];
    /* 0x2e0 */ int time;
    /* 0x2e4 */ char pad2[16];
    /* 0x2f4 */ int lifetime;
    /* 0x2f8 */ int flags;
    /* 0x2fc */ short type;
    /* 0x2fe */ short unknown[3];
    /* 0x304 */ unsigned short id;
    /* 0x306 */ char skip[14];
    /* 0x314 */ float height;
    /* 0x318 */ int timer;
    /* 0x31c */ char tail[36];
} Vehicle;

extern int D_001DAAE8;
extern Vehicle D_00333EC0[];
extern char D_002463A0[];
extern Callbacks D_003B9FC0[];
extern char D_001A5E50[];
extern void drInitVars_Metropolis(void *, float *, int);

Vehicle *vehicleChildSpawn_Metropolis(int type, Moby *source, unsigned int unused,
        int lifetime, float height, int flags)
{
    register Moby *moby __asm__("$6") = source;
    int n = D_001DAAE8;
    register Vehicle *base __asm__("$2") = D_00333EC0;
    Vehicle *v = &base[n];
    register char *clock __asm__("$10") = D_001A5E50;
    register char *ops __asm__("$5") = D_002463A0;

    v->ops = ops;
    v->height = height;
    v->type = type;
    v->uid = (n + 1) | 0x3000000;
    v->body = moby;
    v->id = moby->id;
    v->lifetime = lifetime;
    v->flags = flags;

    *(UyaQuadword *)v->pos = *(UyaQuadword *)moby->pos;
    *(UyaQuadword *)v->angles = *(UyaQuadword *)moby->angles;
    *(UyaQuadword *)v->prevPos = *(UyaQuadword *)moby->pos;
    *(UyaQuadword *)v->prevAngles = *(UyaQuadword *)moby->angles;
    v->callbacks = &D_003B9FC0[type];
    *(UyaQuadword *)v->initialPos = *(UyaQuadword *)moby->pos;
    *(UyaQuadword *)v->initialAngles = *(UyaQuadword *)moby->angles;
    *(UyaQuadword *)v->lastPos = *(UyaQuadword *)moby->pos;
    *(UyaQuadword *)v->lastAngles = *(UyaQuadword *)moby->angles;

    v->timer = 0;
    clearQuadword(v->speed);
    clearQuadword(v->turn);
    v->time = *(int *)(clock + 296);
    __asm__ ("" : : "r"(moby->pos), "r"(v->motion) : "memory");
    drInitVars_Metropolis(v->motion, moby->pos, *(int *)(clock + 296));

    D_001DAAE8++;
    return v;
}
