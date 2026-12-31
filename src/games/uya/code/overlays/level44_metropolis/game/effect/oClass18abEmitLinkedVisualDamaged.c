// shelf-compile-profile: g8_opt_stack_vu0_fpu2_sparkloop_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x20
    /* 0x00 */ Vector velocity;
    /* 0x10 */ Vector origin;
} Shot;

typedef struct { // 0x70
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 gap[71];
    /* 0x68 */ Shot *shot;
} Moby;

typedef struct { // 0x188
    /* 0x000 */ char gap[364];
    /* 0x16c */ u8 *smoke;
    /* 0x170 */ char gap2[20];
    /* 0x184 */ u8 *spark;
} ParticleTables;

extern ParticleTables D_00292FD8;
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern int func_19D650(void);
extern u8 *vaPartType2cSpawnFadeScaleLifetime_Metropolis(
    float *, float *, int, int, unsigned, int, float, float, float, float, float);
extern int randomIntMod_Metropolis(int);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern float D_00242AB0;
extern u8 *vaPartType55SpawnRepeatedOffsetBurst_Metropolis(
    float *, float *, int, int, int, int, int, float, float, float, int);

void oClass18abEmitLinkedVisualDamaged_Metropolis(Moby *owner, UyaQuadword *to, UyaQuadword *from)
{
    register Moby *obj __asm__("$20") = owner;
    Vector end, start, velocity, pos, step, axis, point;
    register Shot *shot __asm__("$23");
    float length;
    int count, i, spin, life, alpha;
    u8 *particle;

    shot = obj->shot;
    *(UyaQuadword *)end = *to;
    *(UyaQuadword *)start = *from;

    length = vecLength_Metropolis(shot->velocity);
    count = (int)(length / .1f);

    *(UyaQuadword *)pos = *(UyaQuadword *)start;
    {
        UyaQuadword x, y;

        /* Keep the initial position copy ahead of both endpoint loads. */
        __asm__ ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)end), "m"(*(UyaQuadword *)pos));
        __asm__ ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)start), "m"(*(UyaQuadword *)pos));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(x) : "j"(y));
        storeVector(step, x);
    }
    /* Retail normalizes before the loop even when the count is zero. */
    vecNormalizeToLength_Metropolis(step, step, length / count);

    effectMotionGetMovementAxisVector_Metropolis(obj->pos, axis, 1);
    for (i = 0; i < count; i++) {
        register unsigned tint __asm__("$8");

        spin = (int)randomSignedFloatRange_Metropolis(1.f, 3.f);
        {
            float factor = randomFloatRange_Metropolis(.1f, .2f);
            register float *out __asm__("$4") = velocity;
            __asm__ ("" : "+r"(out));
            vecScale_Metropolis(out, axis, -(factor * (1.f / 60.f)));
        }

        life = randomIntRangeInclusive_Metropolis(6, 9);
        if (func_19D650() & 2) {
            tint = 0xbb7f40;
            alpha = 96;
        } else {
            tint = 0xff4040;
            alpha = 127;
        }

        __asm__ ("" : : "r"(tint));
        particle = vaPartType2cSpawnFadeScaleLifetime_Metropolis(
            pos, velocity, life, alpha, tint, spin, 1050.f, 10000.f, 1.f, 0.f, 0.f);
        {
            register UyaQuadword x __asm__("vf1");
            register UyaQuadword y __asm__("vf2");

            __asm__ ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)pos));
            __asm__ ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)step));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
            storeVector(pos, x);
        }
        __asm__ ("" : : "r"(72));
        if (particle) {
            particle[2] = D_00292FD8.spark[7];
            if (alpha == 96) {
                particle[3] = 72;
            } else {
                particle[3] = 68;
            }
        }
    }

    {
        /* Emit paired smoke particles at each randomized sample. */
        register float *toPoint __asm__("$22") = obj->pos;
        register float *fromPoint __asm__("$20") = shot->origin;
        register float *sample __asm__("$17") = point;

        for (i = 0; i < 50; ++i) {
            float size;
            register int spin __asm__("$16");

            vecLerp3_Metropolis(sample, fromPoint, toPoint, randomFloatRange_Metropolis(0.f, 1.f));
            spin = randomIntMod_Metropolis(255);
            size = randomFloatRange_Metropolis(.2f, .35f);
            point[0] += randomSignedFloatRange_Metropolis(0.f, .02f);
            point[1] += randomSignedFloatRange_Metropolis(0.f, .02f);
            point[2] += randomSignedFloatRange_Metropolis(0.f, .02f);

            particle = vaPartType55SpawnRepeatedOffsetBurst_Metropolis(
                sample, &D_00242AB0, 9, 0xff1010, spin, 48, 0,
                size * 210000.f, size * .2f * 210000.f, 0.f, 0);
            if (particle)
                particle[2] = D_00292FD8.smoke[0];

            size *= .5f;

            particle = vaPartType55SpawnRepeatedOffsetBurst_Metropolis(
                point, &D_00242AB0, 9, 0x808080, spin, 48, 0,
                size * 210000.f, size * .2f * 210000.f, 0.f, 0);
            if (particle)
                particle[2] = D_00292FD8.smoke[0];
        }
    }
}
