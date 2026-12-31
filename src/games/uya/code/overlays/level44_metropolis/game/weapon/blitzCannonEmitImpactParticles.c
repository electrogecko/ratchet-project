// shelf-compile-profile: g8_opt_stack_vu0_blitzimpact_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

typedef struct { // 0x3a0
    /* 0x000 */ char pad[320];
    /* 0x140 */ Vector velocity;
    /* 0x150 */ char gap[384];
    /* 0x2d0 */ int moving;
    /* 0x2d4 */ char gap2[172];
    /* 0x380 */ Vector axis;
    /* 0x390 */ Vector side;
} Target;

typedef struct { // 0x54
    /* 0x000 */ char pad[80];
    /* 0x050 */ Target *target;
} State;

typedef struct { // 0x6c
    /* 0x000 */ char pad[104];
    /* 0x068 */ State *state;
} Moby;

extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern u8 *vaPartType17SpawnStagedAlphaVelocity_Metropolis(float *, int, float *, unsigned, int, float, float, float, float);
extern u8 *vaPartType2cSpawnFadeScaleLifetime_Metropolis(float *, float *, int, int, int, int, float, float, float, float, float);
extern void quatSineHalfAngle_Metropolis(float *, float *, float);
extern void vecRotateByQuatVector_Metropolis(float *, float *, float *);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern unsigned packRgbBytesMaybeSwap_Metropolis(unsigned, int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(float *, float *, unsigned, unsigned, int, int, int, int, int, float);

void blitzCannonEmitImpactParticles_Metropolis(Moby *m, float *point)
{
    Vector quat;
    Vector dir;
    Vector base;
    Vector origin;
    Vector velocity;
    Vector pos;
    Vector drift;
    Vector offset;
    Vector spark;
    register int frame __asm__("$23");
    float angle = 0.f;
    Target *target;
    int i;
    register int ring __asm__("$21");

    *(UyaQuadword *)base = 0;
    base[0] = .3f;
    base[1] = -1.f;
    base[3] = 1.f;
    target = m->state->target;
    if (!target)
        return;
    *(UyaQuadword *)origin = *(UyaQuadword *)point;
    vecRotateAroundAxis_Metropolis(base, target->axis, target->side, .34906584f);
    *(UyaQuadword *)dir = *(UyaQuadword *)base;
    clearQuadword(drift);
    if (target->moving)
        vecScale_Metropolis(drift, target->velocity, 1.7f);
    vecScale_Metropolis(offset, target->axis, .4f);
    storeLoadedSumXYZ(origin, origin, offset);

    /* Each pair uses the same step but independent position jitter. */
    frame = 68;
    for (ring = 19; ring >= 0; ring--) {
        u8 *part;
        int step;
        float size;
        float magnitude;

        angle = angleAddWrapPi_Metropolis(angle, randomFloatRange_Metropolis(0.f, .62831855f));
        vecScale_Metropolis(velocity, dir, randomFloatRange_Metropolis(.200000018f, .26666668f));
        storeLoadedSumXYZ(velocity, velocity, drift);

        pos[0] = origin[0] + randomSignedFloatRange_Metropolis(0.f, .3f);
        pos[1] = origin[1] + randomSignedFloatRange_Metropolis(0.f, .3f);
        pos[2] = origin[2] + randomSignedFloatRange_Metropolis(0.f, .3f);
        step = (int)randomSignedFloatRange_Metropolis(1.f, 2.f);
        size = randomFloatRange_Metropolis(.2f, .75f);
        part = vaPartType17SpawnStagedAlphaVelocity_Metropolis(pos, step, target->velocity, 0x7f202020,
            0, 0.f, 1.f, 1.01f, size * 210000.f);
        if (part) {
            u8 *data = part + 32;

            *(short *)(part + 10) = 60;
            part[3] = frame;
            part[9] = frame;
            *(float *)(data + 28) = 5.f;
            *(int *)(data + 4) = 3;
            data[10] = 48;
            data[11] = part[10];
        }

        pos[0] = origin[0] + randomSignedFloatRange_Metropolis(0.f, .6f);
        pos[1] = origin[1] + randomSignedFloatRange_Metropolis(0.f, .6f);
        pos[2] = origin[2] + randomSignedFloatRange_Metropolis(0.f, .6f);
        size = randomFloatRange_Metropolis(.2f, 1.75f);
        storeLoadedDifferenceXYZ(pos, pos, velocity);
        vaPartType2cSpawnFadeScaleLifetime_Metropolis(pos, velocity, 6, 127, 0x404040,
            step, size * 210000.f, 500.f, .95f, 0.f, 0.f);

        __asm__ ("abs.s %0,%1" : "=f"(magnitude) : "f"(angle));
        if (magnitude > .00001f) {
            quatSineHalfAngle_Metropolis(quat, target->axis, angle);
            vecRotateByQuatVector_Metropolis(dir, base, quat);
        }
    }

    /* Emit two trailing sparks from the original impact point. */
    vecScale_Metropolis(base, target->axis, randomFloatRange_Metropolis(8.f, 12.f) * (1.f / 60.f));
    for (i = 1; i >= 0; i--) {
        float half = .5f;
        float pitch = randomFloatRange_Metropolis(.2617994f, 1.39626336f);
        float yaw = randomAngleRadians_Metropolis();
        float speed = randomFloatRange_Metropolis(7.f, 10.5f) * (1.f / 60.f);
        unsigned a;
        unsigned b;

        __asm__ ("" : "+f"(half));
        vecFromSphericalAngles_Metropolis(spark, half * speed, yaw, pitch);
        storeLoadedSumXYZ(spark, spark, base);
        spark[2] += .0500000045f;
        a = packRgbBytesMaybeSwap_Metropolis(0x4f007fff, 0);
        b = packRgbBytesMaybeSwap_Metropolis(0x1f00007f, 0);
        vaPartType0fSpawnColorLerpMoveSpin_Metropolis(point, spark, a, b,
            randomIntRangeInclusive_Metropolis(60, 120), 1, -1, -1, 0, half * 40000.f);
    }
}
