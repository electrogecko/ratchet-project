// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector velocity;
    char gap[24];
    u8 *player;
} Shot;

typedef struct {
    char pad[16];
    Vector pos;
    u8 state, gap[71];
    Shot *shot;
} Moby;

extern struct { char gap[212]; u8 *smoke; char gap2[172]; u8 *spark; } D_00292FD8;
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern int func_19D650(void);
extern u8 *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
    float *, float *, int, unsigned, int, int, int, int, float, float, float);
extern int randomIntMod_Metropolis(int);
extern void func_0047B998(float *, float);
extern u8 *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
    float *, float *, unsigned, int, int, int, int, int, int, float);

void n60StormShotEmitFreeTrailParticles_Metropolis(Moby *obj, UyaQuadword *to, UyaQuadword *from)
{
    Vector end, start, velocity, pos, step, smoke;
    Shot *shot;
    float length, size;
    int count, i, spin, life, alpha;
    u8 *particle, *player;
    unsigned color;

    *(UyaQuadword *)end = *to;
    *(UyaQuadword *)start = *from;
    if (!obj || obj->state == 254 || obj->state == 253)
        return;

    shot = obj->shot;
    player = shot->player;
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

    /* Keep the end-size scale as a single-precision multiply. */
    size = 63000.00390625f;
    __asm__ ("" : "+f"(size));

    for (i = 0; i < 10; i++) {
        unsigned tint;

        spin = (int)randomSignedFloatRange_Metropolis(1.f, 3.f);
        {
            float factor = randomFloatRange_Metropolis(.1f, .3f);
            vecScale_Metropolis(velocity, (float *)(player + 592), -(factor * (1.f / 60.f)));
        }

        life = randomIntRangeInclusive_Metropolis(6, 12);
        if (func_19D650() & 2) {
            tint = 0x306fff;
            alpha = 64;
        } else {
            tint = 0x2020ff;
            alpha = 96;
        }

        __asm__ ("" : : "r"(tint));
        particle = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
            pos, velocity, life, tint, spin, alpha, 0, 0, 63000.00390625f, size * .05f, 0.f);
        storeLoadedSumXYZ(pos, pos, step);
        if (particle) {
            register int frame __asm__("$3") = randomIntMod_Metropolis(2) ?
                D_00292FD8.spark[4] : D_00292FD8.spark[5];
            __asm__ ("" : : "r"(frame));
            particle[2] = frame;
            particle[3] = alpha == 64 ? 72 : 68;
        }
    }

    {
        u8 *puff;

        vecScale_Metropolis(smoke, shot->velocity, -1.f / 30.f);
        func_0047B998(smoke, .100000009f);
        smoke[2] += .0500000045f;
        color = randomIntMod_Metropolis(2) ? 0x7f407fff : 0x7f80dfff;
        puff = vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
            obj->pos, smoke, color, 255, randomIntRangeInclusive_Metropolis(10, 20),
            0, -1, -1, 0, 94500.f);
        if (puff) {
            *(float *)(puff + 44) = .00166666671f;
            puff[2] = D_00292FD8.smoke[0];
        }
    }
}
