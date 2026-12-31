// shelf-compile-profile: g8_opt_stack_vu0_impactburst_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x40
    /* 0x000 */ Vector velocity;
    /* 0x010 */ char pad[28];
    /* 0x02c */ void *owner;
    /* 0x030 */ int slot;
    /* 0x034 */ float scale;
} Data;

typedef struct { // 0xb0
    /* 0x000 */ char pad[16];
    /* 0x010 */ Vector pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ char gap[71];
    /* 0x068 */ Data *data;
    /* 0x06c */ char more[62];
    /* 0x0aa */ unsigned short type;
} Moby;

typedef struct { // 0x30
    /* 0x000 */ char pad[24];
    /* 0x018 */ u8 flag;
    /* 0x019 */ u8 active;
    /* 0x01a */ unsigned short type;
    /* 0x01c */ char tail[20];
} Hit;

extern Vector D_0025BA20;
extern void mode8LifecycleNoop_Metropolis(int, Data *, int);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern void vecScale_Metropolis(float *, float *, float);
extern void effectSpawnLinkedStateObject_Metropolis(Hit *, Moby *, int, float *, float);
extern void vaCollMobysSphereFix_Metropolis(float *, int, Moby *, Hit *, float);
extern void sharedEffectBurstCreate_Metropolis(float *, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int, int, int,
    float, float, float, float);
extern void mode8ClearSlotState_Metropolis(int);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void oClass18abEmitLinkedVisualDamaged_Metropolis(Moby *, float *, float *);

void func_0040C9E0(Moby *m)
{
    Vector previous, position;
    Hit hit;
    float *prev;
    register float *point __asm__("$20");
    void *target;
    register float *pos __asm__("$17");
    Data *p = m->data;

    /* Only the moving state saves the old position. Other states pass the stack slot as is. */
    __asm__ ("" : "=m"(previous));
    switch (m->state) {
    case 1:
        *(UyaQuadword *)previous = *(UyaQuadword *)m->pos;
        __asm__ ("" : "+m"(previous));
        prev = previous;
        __asm__ ("" : "+r"(prev));
        storeLoadedSumXYZ(m->pos, p->velocity, m->pos);
        pos = m->pos;
        __asm__ ("" : "+r"(pos));
        mode8LifecycleNoop_Metropolis(p->slot, p, 0);

        if (m->pos[0] < 2.f || m->pos[0] > 1021.f ||
            m->pos[1] < 2.f || m->pos[1] > 1021.f ||
            m->pos[2] < 2.f || m->pos[2] > 1021.f)
            goto remove;

        if (vaCollLineFix_Metropolis(prev, pos, 0, m, 0)) {
            point = D_0025BA20;
            __asm__ ("" : "+r"(point));
            m->state = 2;
            *(UyaQuadword *)m->pos = *(UyaQuadword *)point;
            *(UyaQuadword *)position = *(UyaQuadword *)p->velocity;
            vecScale_Metropolis(position, position, .5f);
            position[3] = 5627.9248f;
            effectSpawnLinkedStateObject_Metropolis(&hit, m, 0x10001, position, p->scale);

            /* The collision result stores the object eight bytes before the point. */
            target = *(void **)((unsigned)point - 8);
            hit.active = 1;
            hit.type = m->type;
            hit.flag = 0;

            if (target) {
                if (target != p->owner)
                    vaCollMobysSphereFix_Metropolis(point, 0, m, &hit, .3f);
            } else
                vaCollMobysSphereFix_Metropolis(point, 0, m, &hit, .6f);
        }
        break;

    case 2:
        sharedEffectBurstCreate_Metropolis(m->pos, 0, 25, 20, 20, 20, 0, 0,
            0, 1, 0, 0, 1, 0, 1, 0,
            0xf78e38, 0xf76300, 0xff7f40, 0xff2000, 0x8fff, 0xff6430,
            0x7fffa060, 0x280000ff, 0xff6430, 0, .25f, 0.f, 0.f, 0.f);
remove:
        mode8ClearSlotState_Metropolis(p->slot);
        vaMobyDeleteFunc_Metropolis(m);
        return;
    }

    *(UyaQuadword *)position = *(UyaQuadword *)m->pos;
    oClass18abEmitLinkedVisualDamaged_Metropolis(m, position, previous);
}
