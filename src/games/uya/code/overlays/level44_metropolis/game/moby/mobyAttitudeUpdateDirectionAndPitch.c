// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001D7CE0

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char gap[16];
    Vector pos;
    char pad[138];
    short type;
    char more[76];
    float yaw;
} Moby;

typedef struct {
    char gap[20];
    float spring, damping, clamp, accel, brake, limit, gravity, threshold, stop;
    int flags;
    char pad[20];
    Vector normal, anchor;
    char gap2[16];
    int constrained;
    char pad2[12];
    float ground;
    int result, last, control;
    Vector velocity;
    float speed, turn;
    int unused[2];
    short contact, air;
    int more[2];
    float distance;
} Attitude;

extern float D_001D7CE0;
extern void springAngleToTargetWithClamp_Metropolis(float *, float, float, float, float, float *, int);
extern float angleAbsDelta_Metropolis(float, float);
extern float vecDistance_Metropolis(float *, float *);
extern float vecDistance3_Metropolis(float *, float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecClampLengthInPlace_Metropolis(float *, float);
extern float vecLength_Metropolis(float *);
extern float vecLength3_Metropolis(float *);
extern void dampSignedFloatTowardTarget_Metropolis(float *, float, float, float, float);

void mobyAttitudeUpdateDirectionAndPitch_Metropolis(
    Moby *m, Attitude *p, float *target, float *unused1, float *unused2, float angle)
{
    Vector desired, delta;
    float diff;
    int flags;

    (void)unused1;
    (void)unused2;

    if (!(p->flags & 16))
        springAngleToTargetWithClamp_Metropolis(&m->yaw, angle, p->spring, p->damping, p->clamp, &p->turn, 0);

    diff = angleAbsDelta_Metropolis(m->yaw, angle);
    if (!(p->flags & 16) && diff > p->threshold) {
        clearQuadword(desired);
        if (diff - p->threshold > p->turn * 30.f)
            p->control |= 2;
    } else {
        p->control &= ~2;
        if (p->flags & 1024)
            p->distance = vecDistance_Metropolis(m->pos, target);
        else
            p->distance = vecDistance3_Metropolis(m->pos, target);
        if (p->distance <= p->stop) {
            clearQuadword(desired);
        } else {
            float speed;
            __asm__("sqrt.s %0,%1" : "=f"(speed) : "f"((p->distance - p->stop) * 2.f * p->brake));
            if (speed > p->limit)
                speed = p->limit;
            if (p->constrained && m->type != 5821) {
                float base = angleAddWrapPi_Metropolis(vaFastArcTan_Metropolis(p->anchor[0] - m->pos[0], p->anchor[1] - m->pos[1]), 3.14159f);
                angle = angleSubWrapPi_Metropolis(angle, base);
                if (angle > D_001D7CE0)
                    angle = D_001D7CE0;
                else if (angle < -D_001D7CE0)
                    angle = -D_001D7CE0;
                angle = angleAddWrapPi_Metropolis(angle, base);
            }
            if (p->flags & 1024) {
                storeLoadedDifferenceXYZ(desired, target, m->pos);
                vecNormalizeToLength_Metropolis(desired, desired, speed);
            } else {
                desired[0] = vaFastCosf_Metropolis(angle) * speed;
                desired[1] = vaFastSinf_Metropolis(angle) * speed;
                desired[2] = 0.f;
            }
        }
    }

    /* Snapshot flags after loading both vectors and before subtracting. */
    {
        register UyaQuadword first __asm__("vf1");
        UyaQuadword second;
        __asm__ volatile ("lqc2 %0,%2\n\tlqc2 %1,%3"
                    : "=j"(first), "=j"(second)
                    : "m"(*(UyaQuadword *)desired), "m"(*(UyaQuadword *)p->velocity));
        flags = p->flags;
        __asm__("vsub.xyz %0,%0,%1" : "+j"(first) : "j"(second), "r"(flags));
        storeVector(delta, first);
        __asm__ ("" : : "r"(flags));
    }
    {
        float *velocity = p->velocity;

        if (!(flags & 1024))
            delta[2] = 0.f;
        if (vecDot3_Metropolis(desired, velocity) > 0.f)
            vecClampLengthInPlace_Metropolis(delta, p->accel);
        else
            vecClampLengthInPlace_Metropolis(delta, p->brake);
    }
    storeLoadedSumXYZ(p->velocity, p->velocity, delta);
    /* Reload flags after writing the updated velocity. */
    __asm__("" : : : "memory");
    if (p->flags & 1024)
        p->speed = vecLength_Metropolis(p->velocity);
    else
        p->speed = vecLength3_Metropolis(p->velocity);

    if (!(p->flags & 4)) {
        if (p->ground < m->pos[2]) {
            if (p->air < 2 && m->pos[2] - p->ground < .15f &&
                vaFastArcTan_Metropolis(p->normal[2], vecLength3_Metropolis(p->normal)) > .08726646f &&
                -vecDot3_Metropolis(p->velocity, p->normal) < p->velocity[2])
                p->velocity[2] = -vecDot3_Metropolis(p->velocity, p->normal);
            p->velocity[2] -= p->gravity;
            if (!p->contact)
                p->result |= 32;
        } else {
            if (p->velocity[2] > p->ground - m->pos[2])
                p->velocity[2] = p->ground - m->pos[2];
            else if (p->velocity[2] < 0.f)
                p->velocity[2] = 0.f;
            dampSignedFloatTowardTarget_Metropolis(p->velocity + 2, p->ground - m->pos[2], 1.f / 90.f, 1.f / 90.f, 1.f);
        }
    }
}
