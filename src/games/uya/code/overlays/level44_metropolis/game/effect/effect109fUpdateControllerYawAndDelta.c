// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[272];
    Vector motion, gap[31], goal, pad2, anchor;
} Actor;

typedef struct {
    char pad[16];
    Vector pos;
    char gap[72];
    Actor *actor;
    char gap2[140];
    float yaw;
} Moby;

typedef struct {
    char pad[20];
    float a, b, c, gap[3], gravity, maxTurn;
    int pad2, flags;
    char gap2[20];
    Vector normal;
    char gap3[48];
    float floor;
    int state, pad3, status;
    Vector velocity;
    float speed, turnSpeed;
    char gap4[8];
    short timer, contacts;
} Control;

extern void springAngleToTargetWithClamp_Metropolis(float *, float, float, float, float, float *, int);
extern float angleAbsDelta_Metropolis(float, float);
extern float vecDistance3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float vecLength3_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float vecDot3_Metropolis(float *, float *);
extern void dampSignedFloatTowardTarget_Metropolis(float *, float, float, float, float);

void effect109fUpdateControllerYawAndDelta_Metropolis(Moby *obj, Control *control, float yaw)
{
    Actor *p = obj->actor;
    Vector unused, delta;
    float angle, distance;

    if (!(control->flags & 16))
        springAngleToTargetWithClamp_Metropolis(&obj->yaw, yaw, control->a, control->b,
                                                control->c, &control->turnSpeed, 0);
    angle = angleAbsDelta_Metropolis(obj->yaw, yaw);
    if (!(control->flags & 16) && angle > control->maxTurn) {
        float excess = angle - control->maxTurn;
        clearQuadword(unused);
        if (control->turnSpeed * 30.f < excess)
            control->status |= 2;
    }

    distance = vecDistance3_Metropolis(obj->pos, p->anchor);
    storeLoadedDifferenceXYZ(delta, p->goal, obj->pos);
    delta[2] = 0.f;
    vecScale_Metropolis(delta, delta, .04f);
    storeLoadedDifferenceXYZ(delta, delta, p->motion);
    if (distance > 1.3f)
        vecScale_Metropolis(delta, delta, .13f);
    else
        vecScale_Metropolis(delta, delta, .25f);
    delta[2] *= .9f;
    storeLoadedSumXYZ(p->motion, p->motion, delta);

    if (control->flags & 0x400)
        control->speed = vecLength_Metropolis(control->velocity);
    else
        control->speed = vecLength3_Metropolis(control->velocity);

    if (!(control->flags & 4)) {
        if (control->floor < obj->pos[2]) {
            if (control->contacts < 2 && obj->pos[2] - control->floor < .15f &&
                vaFastArcTan_Metropolis(control->normal[2], vecLength3_Metropolis(control->normal)) > .08726646f &&
                -vecDot3_Metropolis(control->velocity, control->normal) < control->velocity[2])
                control->velocity[2] = -vecDot3_Metropolis(control->velocity, control->normal);
            control->velocity[2] -= control->gravity;
            if (!control->timer)
                control->state |= 32;
        } else {
            float height = control->floor - obj->pos[2];
            if (control->velocity[2] > height)
                control->velocity[2] = height;
            else if (control->velocity[2] < 0.f)
                control->velocity[2] = 0.f;
            dampSignedFloatTowardTarget_Metropolis(&control->velocity[2],
                control->floor - obj->pos[2], .01111111138f, .01111111138f, 1.f);
        }
    }
}
