// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB87C D_001DB880 D_001DB884 D_001DB888

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;
typedef struct {
    Vector velocity;
    Moby *owner;
    float damage;
    u8 pad[8];
    float size;
    int timer, pad2, source;
    unsigned event;
    u8 active, pad3[3];
    float minSpeed, maxSpeed;
    int color, fade, flash, team;
} Shot;

struct Moby {
    u8 pad[16];
    Vector pos;
    u8 state, pad1[2], alpha, pad2[8];
    float scale;
    u8 draw, enabled;
    short range;
    unsigned short flags;
    u8 pad3[2];
    long lights;
    u8 pad4[40];
    Shot *shot;
    u8 pad5[84];
    Vector matrix[3], rotation;
};

extern int D_001DB87C, D_001DB880, D_001DB884, D_001DB888;
extern float D_00242AB0;
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern float vecLength_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vecLength3_Metropolis(float *);
extern void matrixFromEuler3x3_Metropolis(Vector *, float *);
extern float randomFloatRange_Metropolis(float, float);
/* Keep the EE scalar and pointer arguments in their respective register banks. */
extern void *spawnFlash(float *, int, int, int, float, float, int, float *, float, int)
    __asm__("vaPartType35SpawnTwoPhaseScaleFade_Metropolis");
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);

Moby *effectOClass0ea7Create_Metropolis(Moby *owner, float *direction, float *pos, int source,
                                       unsigned event, int active, int team, float damage)
{
    Moby *obj = vaMobyCreateFunc_Metropolis(0xea7, 128);
    Shot *p;
    float speed, size;
    int fade;

    if (obj) {
        obj->draw = 255;
        obj->range = 255;
        obj->enabled = 1;
        obj->state = 0;
        p = obj->shot;
        obj->lights = owner->lights;
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)pos;
        *(UyaQuadword *)p->velocity = *(UyaQuadword *)direction;
        p->owner = owner;
        p->damage = damage;
        p->size = 0.15f;
        obj->flags |= 0x208;
        p->source = source;
        p->event = event;
        p->active = active;

        speed = vecLength_Metropolis(direction) * 0.8f;
        p->minSpeed = -speed;
        p->maxSpeed = speed;
        obj->rotation[2] = angleAddWrapPi_Metropolis(
            vaFastArcTan_Metropolis(direction[0], direction[1]), 1.57079637f);
        obj->rotation[0] = -vaFastArcTan_Metropolis(vecLength3_Metropolis(direction), direction[2]);
        matrixFromEuler3x3_Metropolis(obj->matrix, obj->rotation);
        obj->alpha = 128;
        obj->flags |= 0x100;
        obj->scale = 0.0725f;
        p->timer = 0;

        size = randomFloatRange_Metropolis(1.5f, 3.0f);
        switch (team) {
        case 1:
            p->color = D_001DB884;
            p->fade = D_001DB888;
            p->flash = D_001DB884;
            break;
        case 0:
        default:
            p->color = D_001DB87C;
            p->fade = D_001DB880;
            p->flash = 0x80803010;
            break;
        }
        p->team = team;

        fade = 10;
        spawnFlash(obj->pos, 15, p->flash, 0, size * 0.3f, size,
                   fade, &D_00242AB0, 0.0f, 0);
        fade = 10;
        /* Preserve the separate nontrapping EE negation of the second fade. */
        __asm__ ("negu %0,%0" : "+r"(fade));
        spawnFlash(obj->pos, 15, -1, 1, size * 0.04f, size * 0.4f,
                   fade, &D_00242AB0, 0.0f, 0);
        vaSoundMobyPlayFunc_Metropolis(0, 0, obj);
    }

    return obj;
}
