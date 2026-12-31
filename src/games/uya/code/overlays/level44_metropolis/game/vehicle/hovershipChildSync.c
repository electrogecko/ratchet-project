// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    u8 pad[6676];
    u8 local;
    u8 pad1[2883];
    u8 *network;
    u8 pad2[10196];
    Vector target;
    u8 pad3[40];
    float yaw;
} Player;

typedef struct {
    u8 pad[176];
    Vector anchor;
    u8 pad1[304];
    Vector position, rotation;
    u8 pad2[96];
    Vector delta, spring;
    u8 pad3[72];
    Player *player;
    u8 pad4[28];
    int flags;
    u8 pad5[20];
    float speed;
} Vehicle;

typedef struct {
    u8 pad[656];
    Vector delta;
    u8 pad1[200];
    float height;
    u8 pad2[24];
    Vehicle *vehicle;
} State;

typedef struct {
    u8 pad[16];
    Vector position;
    u8 pad1[72];
    State *state;
    u8 pad2[132];
    Vector rotation;
} Moby;

extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float angleAbsDelta_Metropolis(float, float);
extern void normalizeAngleToTarget_Metropolis(float *, int, float, float);
extern void hovershipUpdateChildCollisionAndEffects_Metropolis(Moby *);
extern void vehicleChildCheckDeathBarrier_Metropolis(Vehicle *, float);
extern void springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void hovershipChildUpdate_Metropolis(Moby *);

void hovershipChildSync_Metropolis(Moby *obj)
{
    State *p = obj->state;
    Vehicle *v = p->vehicle;
    Vector delta;
    Player *player;

    if (!(v->flags & 2)) {
        player = v->player;
        if (player && !player->local && (*(int *)(player->network + 428) & 4)) {
            float distance, step, rate;

            storeLoadedDifferenceXYZ(delta, player->target, obj->position);
            distance = vecLength_Metropolis(delta);
            step = 0.0f;
            if (distance < 1.5f)
                step = 1.0f;
            else if (distance < 3.0f)
                step = 1.75f;
            else if (distance < 5.0f)
                step = 2.5f;
            /* At five units or more the full displacement is applied. */
            if (step > 0.0f) {
                vecScale_Metropolis(delta, delta, step / 10.0f);
            }
            addLoadedOffset(obj->position, obj->position, delta);
            p->height = obj->position[2];
            rate = angleAbsDelta_Metropolis(obj->rotation[2], v->rotation[2]) > 0.785398185f ? 120.0f : 10.0f;
            normalizeAngleToTarget_Metropolis(&obj->rotation[2], 0, player->yaw,
                rate * .0174532924f * (1.0f / 60.0f));
        } else {
            float rate;

            subtractLoadedOffset(delta, v->position, obj->position);
            vecScale_Metropolis(delta, delta, 0.1f);
            addLoadedOffset(obj->position, obj->position, delta);
            p->height = obj->position[2];
            rate = angleAbsDelta_Metropolis(obj->rotation[2], v->rotation[2]) > 0.785398185f ? 120.0f : 10.0f;
            normalizeAngleToTarget_Metropolis(&obj->rotation[2], 0, v->rotation[2],
                rate * .0174532924f * (1.0f / 60.0f));
        }
    }

    if (v->flags & 2) {
        {
            UyaQuadword anchor, local;
            __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvsub.xyz %0,%0,%1"
                     : "=j"(anchor), "=j"(local)
                     : "m"(*(UyaQuadword *)v->anchor), "m"(*(UyaQuadword *)obj->position));
            storeVector(p->delta, anchor);
        }
        *(UyaQuadword *)v->delta = *(UyaQuadword *)p->delta;
        v->speed = vecLength_Metropolis(p->delta);
        if (v->speed < .00166666682f)
            v->speed = 0.0f;

        hovershipUpdateChildCollisionAndEffects_Metropolis(obj);
        vehicleChildCheckDeathBarrier_Metropolis(v, 50.0f);
        springAngleToTarget_Metropolis(obj->rotation, v->spring, v->rotation[0],
            .0020362176f, .01f, .174532935f, 0);
        springAngleToTarget_Metropolis(obj->rotation + 1, v->spring + 1, v->rotation[1],
            .0020362176f, .01f, .174532935f, 0);
        {
            /* Issue the final angle load before setting up both pointers. */
            register float target __asm__("$f12") = v->rotation[2];
            __asm__ ("" : "+f"(target));
            {
                register float *yaw __asm__("$4") = obj->rotation + 2;
                register float *spring __asm__("$5") = v->spring + 2;
                __asm__ ("" : "+r"(spring) : "r"(yaw), "f"(target));
                springAngleToTarget_Metropolis(yaw, spring, target,
                    .0020362176f, .01f, .174532935f, 0);
            }
        }
    } else {
        hovershipChildUpdate_Metropolis(obj);
    }
}
