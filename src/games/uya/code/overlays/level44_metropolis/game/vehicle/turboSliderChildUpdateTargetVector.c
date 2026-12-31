// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { u8 pad[428]; int flags; } Input;

typedef struct {
    u8 pad[6676], local, pad1[2883];
    Input *input;
    u8 pad2[10196];
    Vector pos;
    u8 pad3[40];
    float yaw;
} Player;

typedef struct {
    u8 pad[176];
    Vector pos;
    u8 pad1[304];
    Vector target, rotation;
    u8 pad2[200];
    Player *player;
    u8 pad3[28];
    int flags;
} Child;

typedef struct {
    int pad;
    float limit;
    u8 pad1[20];
    float stiffness, damping;
} Tuning;

typedef struct {
    u8 pad[1616];
    Vector velocity;
    u8 pad1[112];
    Child *child;
    u8 pad2[60];
    unsigned short flags;
    u8 pad3[14];
    Tuning *tuning;
} Slider;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 pad1[72];
    Slider *slider;
    u8 pad2[80], action, pad3[51];
    Vector rotation;
} Moby;

extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float angleAbsDelta_Metropolis(float, float);
extern void normalizeAngleToTarget_Metropolis(float, float, float *, int);
extern float springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void turboSliderChildUpdateControl_Metropolis(Moby *);

void turboSliderChildUpdateTargetVector_Metropolis(Moby *obj)
{
    Slider *p = obj->slider;
    Child *child = p->child;
    Tuning *t = p->tuning;
    Vector delta;

    if (!t || (obj->action == 11 && (p->flags & 8)))
        return;

    if (!(child->flags & 2)) {
        Player *player = child->player;
        if (player && !player->local && (player->input->flags & 4)) {
            float distance, factor;
            float speed, gap;

            storeLoadedDifferenceXYZ(delta, player->pos, obj->pos);
            distance = vecLength_Metropolis(delta);
            factor = 0.0f;
            if (distance < 1.5f)
                factor = 1.0f;
            else if (distance < 3.0f)
                factor = 1.75f;
            else if (distance < 5.0f)
                factor = 2.5f;
            /* At five units or more, add the unscaled delta. */
            if (factor > 0.0f)
                vecScale_Metropolis(delta, delta, factor / 10.0f);
            storeLoadedSumXYZ(obj->pos, obj->pos, delta);
            __asm__ ("" : : : "memory");

            gap = angleAbsDelta_Metropolis(obj->rotation[2], child->rotation[2]);
            speed = 10.0f;
            if (gap > 0.785398185f)
                speed = 120.0f;
            normalizeAngleToTarget_Metropolis(player->yaw,
                speed * 0.0174532925f * (1.0f / 60.0f), &obj->rotation[2], 0);
        } else {
            float speed, gap;

            storeLoadedDifferenceXYZ(delta, child->target, obj->pos);
            vecScale_Metropolis(delta, delta, 0.1f);
            storeLoadedSumXYZ(obj->pos, obj->pos, delta);
            __asm__ ("" : : : "memory");

            gap = angleAbsDelta_Metropolis(obj->rotation[2], child->rotation[2]);
            speed = 10.0f;
            if (gap > 0.785398185f)
                speed = 120.0f;
            normalizeAngleToTarget_Metropolis(child->rotation[2],
                speed * 0.0174532925f * (1.0f / 60.0f), &obj->rotation[2], 0);
        }
    }

    if (child->flags & 2) {
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)child->pos;
        springAngleToTarget_Metropolis(&obj->rotation[0], &p->velocity[0], child->rotation[0],
                                      t->stiffness, t->damping, t->limit * (1.0f / 60.0f), 0);
        springAngleToTarget_Metropolis(&obj->rotation[1], &p->velocity[1], child->rotation[1],
                                      t->stiffness, t->damping, t->limit * (1.0f / 60.0f), 0);
        springAngleToTarget_Metropolis(&obj->rotation[2], &p->velocity[2], child->rotation[2],
                                      t->stiffness, t->damping, t->limit * (1.0f / 60.0f), 0);
    } else {
        turboSliderChildUpdateControl_Metropolis(obj);
    }
}
