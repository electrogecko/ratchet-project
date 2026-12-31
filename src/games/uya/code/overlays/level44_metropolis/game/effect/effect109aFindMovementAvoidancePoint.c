// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef union { UyaQuadword q; float f[4]; } Vector;
typedef struct Moby Moby;

typedef struct {
    char pad[120];
    float height;
    char gap[436];
    Moby *target;
    char gap2[44];
    Vector next, goal, pad1, best;
    char gap3[8];
    float clearance;
} Actor;

struct Moby {
    char pad[16];
    Vector pos;
    char gap[72];
    Actor *actor;
    char gap2[62];
    short type;
};

extern struct { char pad[24]; Moby *hit; } D_0025BA00;
extern Vector D_0025BA20;
extern float vecDistance_Metropolis(float *, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern float vaFastArcTan_Metropolis(float, float);
extern float vecLength3_Metropolis(float *);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float vecDistance3_Metropolis(float *, float *);

static inline void offsetPoint(Vector *point, Vector *from)
{
    UyaQuadword start, step;
    __asm__ ("lqc2 %0,%1" : "=j"(start) : "m"(from->q), "m"(point->q));
    __asm__ ("lqc2 %0,%1" : "=j"(step) : "m"(point->q));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(start) : "j"(step));
    storeVector(point->f, start);
}

static inline void hitDelta(Vector *diff, Moby *obj)
{
    UyaQuadword pos = loadVector(obj->pos.f), hit;
    __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(D_0025BA20.f[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(pos) : "j"(hit));
    storeVector(diff->f, pos);
}

void effect109aFindMovementAvoidancePoint_Metropolis(Moby *obj)
{
    Vector from, to, point, delta, diff;
    Actor *p = obj->actor;
    float angle, length, degrees, offset, distance;

    p->next.q = p->goal.q;
    from.q = obj->pos.q;
    to.q = p->goal.q;
    from.f[2] += p->height;
    to.f[2] += p->height;
    if (vecDistance_Metropolis(from.f, to.f) < 30.f && !vaCollLineFix_Metropolis(from.f, to.f, 16, obj, 0))
        return;
    if (D_0025BA00.hit && D_0025BA00.hit == p->target)
        return;

    for (degrees = 10.f; degrees <= 100.f; degrees += 10.f) {
        storeLoadedDifferenceXYZ(delta.f, to.f, from.f);
        angle = vaFastArcTan_Metropolis(delta.f[0], delta.f[1]);
        length = vecLength3_Metropolis(delta.f);
        if (length < 15.f)
            length = 15.f;

        /* Only the positive sweep compares the hit with the previous best. */
        offset = degrees * .017453292f;
        point.f[0] = vaFastCosf_Metropolis(angleAddWrapPi_Metropolis(offset, angle)) * length;
        point.f[1] = vaFastSinf_Metropolis(angleAddWrapPi_Metropolis(offset, angle)) * length;
        point.f[2] = 0.f;
        offsetPoint(&point, &from);
        if (point.f[0] < 0.f)
            point.f[0] = .5f;
        if (point.f[1] < 0.f)
            point.f[1] = .5f;
        if (point.f[2] < 0.f)
            point.f[2] = .5f;
        if (vecDistance_Metropolis(from.f, point.f) < 30.f &&
            !vaCollLineFix_Metropolis(from.f, point.f, 16, obj, 0)) {
            p->next.q = point.q;
            return;
        }
        if (D_0025BA00.hit && D_0025BA00.hit == p->target)
            p->next.q = point.q;
        else if (D_0025BA00.hit && D_0025BA00.hit->type == obj->type) {
            p->next.q = obj->pos.q;
            return;
        }

        hitDelta(&diff, obj);
        distance = vecLength3_Metropolis(diff.f);
        if (distance > p->clearance && degrees < 60.f &&
            vecDistance3_Metropolis(D_0025BA20.f, p->goal.f) < vecDistance3_Metropolis(p->best.f, p->goal.f)) {
            p->clearance = distance;
            p->best.q = D_0025BA20.q;
        }

        offset = -(degrees * .017453292f);
        point.f[0] = vaFastCosf_Metropolis(angleAddWrapPi_Metropolis(offset, angle)) * length;
        point.f[1] = vaFastSinf_Metropolis(angleAddWrapPi_Metropolis(offset, angle)) * length;
        point.f[2] = 0.f;
        offsetPoint(&point, &from);
        if (point.f[0] < 0.f)
            point.f[0] = .5f;
        if (point.f[1] < 0.f)
            point.f[1] = .5f;
        if (point.f[2] < 0.f)
            point.f[2] = .5f;
        if (vecDistance_Metropolis(from.f, point.f) < 30.f &&
            !vaCollLineFix_Metropolis(from.f, point.f, 16, obj, 0)) {
            p->next.q = point.q;
            return;
        }
        if (D_0025BA00.hit && D_0025BA00.hit == p->target)
            p->next.q = point.q;
        else if (D_0025BA00.hit && D_0025BA00.hit->type == obj->type) {
            p->next.q = obj->pos.q;
            return;
        }

        hitDelta(&diff, obj);
        distance = vecLength3_Metropolis(diff.f);
        if (distance > p->clearance && degrees < 60.f) {
            p->clearance = distance;
            p->best.q = D_0025BA20.q;
        }
    }
}
