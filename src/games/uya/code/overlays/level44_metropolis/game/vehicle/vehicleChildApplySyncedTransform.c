// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    u8 pad[6676], active, pad1[13167];
    int flags;
} Player;

typedef struct {
    Vector pad, position, pad1[13], rotation;
} Moby;

typedef struct {
    void (*reset)(Moby *);
    void (*sample)(Moby *);
    void (*apply)(Moby *);
    int pad[4];
} Ops;

typedef struct {
    Vector pad[2];
    u8 history[144];
    Vector estimate, pad1[5];
    float *config;
    u8 pad2[12];
    Vector snapshot, pad3[12], last, lastAngles, pad4[2], position, angles, pad5[2];
    Vector speed, pad6, spawn, spawnAngles, origin, offset;
    Moby *moby;
    int pad7;
    Player *pilot, *passenger;
    int time, pad8[5];
    unsigned flags;
    short type;
    u8 pad9[2], active, pad10[15];
    float weight;
    int pad11, remaining;
} Vehicle;

extern Ops D_003372C8[];
extern int D_001A5E50[];
extern void vecScale_Metropolis(float *, const float *, float);
extern void drInitVars_Metropolis(void *, float *, int);
extern void transformHistoryApplySample_Metropolis(void *, float *, int *);

void vehicleChildApplySyncedTransform_Metropolis(Vehicle *v)
{
    Vector delta;
    int tick;
    float *sample = 0;
    Moby *moby = v->moby;

    if (v->pilot && !v->pilot->active && (v->pilot->flags & 1))
        return;
    if (v->passenger && !v->passenger->active && (v->passenger->flags & 1))
        return;

    tick = 0;
    if (v->flags & 1) {
        sample = v->last;
        tick = v->time;
        v->flags &= ~1;
    }

    if (v->flags & 2) {
        vecScale_Metropolis(delta, v->offset, 1.0f - v->remaining / 30.0f);
        {
            UyaQuadword x, y;
            __asm__ volatile("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)v->origin));
            __asm__ volatile("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)delta));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
            storeVector(v->estimate, x);
        }
        /* Finish writing the estimate before advancing the countdown. */
        __asm__ volatile("" : : : "memory");
        if (--v->remaining <= 0) {
            drInitVars_Metropolis(v->history, v->estimate, D_001A5E50[74]);
            clearQuadword(v->speed);
            v->weight = 0.0f;
            v->flags = (v->flags & ~0x22) | 8;
        }
    } else {
        transformHistoryApplySample_Metropolis(v->history, sample, &tick);
    }

    if (v->flags & 16) {
        tick = v->time;
        v->flags = (v->flags & ~16) | 8;
        drInitVars_Metropolis(v->history, v->spawn, tick);
        if (D_003372C8[v->type].reset)
            D_003372C8[v->type].reset(moby);
        *(UyaQuadword *)moby->position = *(UyaQuadword *)v->spawn;
        *(UyaQuadword *)moby->rotation = *(UyaQuadword *)v->spawnAngles;
        *(UyaQuadword *)v->last = *(UyaQuadword *)moby->position;
        *(UyaQuadword *)v->lastAngles = *(UyaQuadword *)moby->rotation;
    }

    if (D_003372C8[v->type].apply)
        ((Ops *)(v->type * sizeof(Ops) + (unsigned)D_003372C8))->apply(moby);
}
