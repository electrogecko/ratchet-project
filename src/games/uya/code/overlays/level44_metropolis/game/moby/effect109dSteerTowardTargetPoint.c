// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB6DC D_001DB618

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[272];
    Vector velocity;
    char pad2[324];
    int mode;
    char pad3[40];
    int blocked;
    char pad4[76];
    Vector target;
    char pad5[80];
    Vector center;
} Steering;

typedef struct {
    char pad[16];
    Vector pos;
    char pad2[72];
    Steering *state;
} Moby;

extern float D_001DB6DC, D_001DB618;
extern float vecDistance3_Metropolis(float *, float *);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern int effectMotionAdvanceAndResolveCollision_Metropolis(Moby *, float *, int, float, float, float);
extern float vaFastArcTan_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);

void effect109dSteerTowardTargetPoint_Metropolis(Moby *obj, Vector point)
{
    Steering *p = obj->state;
    Vector delta;
    float radius, distance;

    if (p->mode == 1337) {
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)point;
        return;
    }

    radius = vecDistance3_Metropolis(obj->pos, p->center);
    storeLoadedDifferenceXYZ(delta, p->target, obj->pos);
    distance = vecLength_Metropolis(delta);
    if (distance < D_001DB6DC * (1.0f / 60.0f))
        return;

    vecScale_Metropolis(delta, delta, 0.04f);
    storeDifferenceXYZ(delta, delta, p->velocity);
    if (radius > D_001DB618)
        vecScale_Metropolis(delta, delta, 0.13f);
    else
        vecScale_Metropolis(delta, delta, 0.25f);
    delta[2] *= 0.9f;
    storeSumXYZ(p->velocity, p->velocity, delta);

    if (effectMotionAdvanceAndResolveCollision_Metropolis(obj, p->velocity, 0, 0.7f, 0.4f, 0.0f)) {
        if (distance > 10.0f && ++p->blocked > 20) {
            *(UyaQuadword *)obj->pos = *(UyaQuadword *)p->target;
            p->blocked = 0;
        }
    } else {
        p->blocked = 0;
    }

    if (radius < 1.1f) {
        float gap = 1.1f - radius;
        float angle = vaFastArcTan_Metropolis(p->center[0] - obj->pos[0],
                                               p->center[1] - obj->pos[1]);
        p->velocity[0] -= gap * vaFastCosf_Metropolis(angle) * 0.1f;
        p->velocity[1] -= gap * vaFastSinf_Metropolis(angle) * 0.1f;
    }
}
