// shelf-compile-profile: g8_opt_stack_vu0_lockrings_ps2eeas
// shelf-hoist-only: D_001DB9D0 D_001DB9D4 D_001DB9D8 D_001DB9DC D_001DB9E0 D_001DB9E4 D_001DB9E8 D_001DB9EC D_001DB9F0 D_001DB9F4 D_001DB9F8

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x3a0
    /* 0x000 */ char pad[320];
    /* 0x140 */ Vector velocity;
    /* 0x150 */ char gap[384];
    /* 0x2d0 */ int moving;
    /* 0x2d4 */ char gap2[172];
    /* 0x380 */ Vector axis;
    /* 0x390 */ Vector side;
} Target;

typedef struct { // 0x44
    /* 0x000 */ char pad[64];
    /* 0x040 */ Target *target;
} State;

typedef struct { // 0xf0
    /* 0x000 */ char pad[16];
    /* 0x010 */ Vector pos;
    /* 0x020 */ char gap[72];
    /* 0x068 */ State *state;
    /* 0x06c */ char gap2[80];
    /* 0x0bc */ unsigned char timer;
    /* 0x0bd */ char tail[3];
    /* 0x0c0 */ Vector basis[3];
} Moby;

typedef struct { // 0x40
    /* 0x000 */ int pad;
    /* 0x004 */ unsigned color;
    /* 0x008 */ int gap;
    /* 0x00c */ unsigned tint;
    /* 0x010 */ Vector pos;
    /* 0x020 */ Vector origin;
    /* 0x030 */ Vector data;
} Part;

extern float D_001DB9D0, D_001DB9D4, D_001DB9E4, D_001DB9E8, D_001DB9EC;
extern float D_001DB9F0, D_001DB9F4, D_001DB9F8;
extern int D_001DB9D8, D_001DB9DC, D_001DB9E0;
extern void vecTransformByMatrix3_Metropolis(float *, float *, Vector *);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern Part *vaPartType13SpawnRotatingAlphaDecay_Metropolis(float *, float *);
extern void quatSineHalfAngle_Metropolis(float *, float *, float);
extern void vecRotateByQuatVector_Metropolis(float *, float *, float *);
extern float randomSignedFloatRange_Metropolis(float, float);
extern unsigned char *vaPartType2cSpawnFadeScaleLifetime_Metropolis(float *, float *, int, int, int, int, float, float, float, float, float);

void miniRocketTubeEmitLockOnEffects_Metropolis(Moby *m)
{
    Vector quat;
    Vector dir;
    Vector base;
    Vector origin;
    Vector velocity;
    Vector pos;
    Vector drift;
    Target *target = m->state->target;
    float angle;
    int i;

    if (!target)
        return;

    *(UyaQuadword *)base = 0;
    base[0] = .3f;
    base[1] = -1.f;
    base[3] = 1.f;
    vecTransformByMatrix3_Metropolis(base, base, m->basis);
    storeSumXYZ(origin, m->pos, base);
    m->timer = 6;

    /* Emit the first ring from a fixed twenty-degree cone. */
    vecRotateAroundAxis_Metropolis(base, target->axis, target->side, .34906584f);
    *(UyaQuadword *)dir = *(UyaQuadword *)base;
    angle = 0.f;
    for (i = 19; i >= 0; i--) {
        Part *p;

        angle = angleAddWrapPi_Metropolis(angle, randomFloatRange_Metropolis(0.f, .62831855f));
        vecScale_Metropolis(velocity, dir, randomFloatRange_Metropolis(.100000009f, .3f));
        p = vaPartType13SpawnRotatingAlphaDecay_Metropolis(origin, velocity);
        if (p) {
            float *data = p->data;

            vecScale_Metropolis(velocity, dir, .75f);
            storeLoadedSumXYZ(p->pos, origin, velocity);
            *(UyaQuadword *)p->origin = *(UyaQuadword *)origin;
            data[3] = 2.f;
            p->pos[3] = .05f;
            p->origin[3] = .5f;
            p->color = p->tint = 0x307f7f7f;
        }
        if (__builtin_fabsf(angle) > .00001f) {
            quatSineHalfAngle_Metropolis(quat, target->axis, angle);
            vecRotateByQuatVector_Metropolis(dir, base, quat);
        }
    }

    /* The second ring inherits the moving target velocity. */
    angle = 0.f;
    vecRotateAroundAxis_Metropolis(base, target->axis, target->side, D_001DB9D0 * .017453292f);
    *(UyaQuadword *)dir = *(UyaQuadword *)base;
    clearQuadword(drift);
    if (target->moving)
        vecScale_Metropolis(drift, target->velocity, 1.7f);
    for (i = 19; i >= 0; i--) {
        int duration;
        int step;
        float scale;
        float magnitude;

        angle = angleAddWrapPi_Metropolis(angle, randomFloatRange_Metropolis(0.f, .62831855f));
        vecScale_Metropolis(velocity, dir,
            randomFloatRange_Metropolis(D_001DB9E8 * (1.f / 60.f), D_001DB9EC * (1.f / 60.f)));
        storeSumXYZ(velocity, velocity, drift);

        duration = D_001DB9E0;
        step = (int)randomSignedFloatRange_Metropolis(1.f, 2.f);
        pos[0] = origin[0] + randomSignedFloatRange_Metropolis(0.f, D_001DB9D4);
        pos[1] = origin[1] + randomSignedFloatRange_Metropolis(0.f, D_001DB9D4);
        pos[2] = origin[2] + randomSignedFloatRange_Metropolis(0.f, D_001DB9D4);
        scale = randomFloatRange_Metropolis(D_001DB9F0, D_001DB9F4);
        /* Only xyz are consumed by the particle placement. */
        storeLoadedDifferenceXYZ(pos, pos, velocity);
        vaPartType2cSpawnFadeScaleLifetime_Metropolis(pos, velocity, duration,
            D_001DB9D8, D_001DB9DC, step, scale * 210000.f, D_001DB9F8, D_001DB9E4, 0.f, 0.f);

        __asm__ ("abs.s %0,%1" : "=f"(magnitude) : "f"(angle));
        if (magnitude > .00001f) {
            quatSineHalfAngle_Metropolis(quat, target->axis, angle);
            vecRotateByQuatVector_Metropolis(dir, base, quat);
        }
    }
}
