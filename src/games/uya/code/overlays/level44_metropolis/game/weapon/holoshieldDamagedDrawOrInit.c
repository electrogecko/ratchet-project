// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector velocity;
    char gap[4];
    int age;
    char gap2[20];
    u8 *player;
} Shot;

typedef struct {
    char pad[16];
    Vector pos;
    u8 gap[72];
    Shot *shot;
} Moby;

extern struct { char gap[92]; u8 *spark; char gap2[116]; u8 *smoke; } D_00292FD8;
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
extern void func_0047B998(float *, float);
extern u8 *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
    float *, float *, unsigned, int, int, int, int, int, int, float);

void holoshieldDamagedDrawOrInit_Metropolis(Moby *obj, UyaQuadword *to, UyaQuadword *from)
{
    Vector end, start, velocity, pos, step, smoke;
    register Shot *shot __asm__("$20");
    float length;
    int count, i, spin, life, alpha;
    u8 *particle, *player;
    unsigned color;

    *(UyaQuadword *)end = *to;
    *(UyaQuadword *)start = *from;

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

    for (i = 0; i < count; i++) {
        register unsigned tint __asm__("$8");

        spin = (int)randomSignedFloatRange_Metropolis(1.f, 3.f);
        {
            float factor = randomFloatRange_Metropolis(.1f, .2f);
            register float *out __asm__("$4") = velocity;
            __asm__ ("" : "+r"(out));
            vecScale_Metropolis(out, (float *)(player + 592), -(factor * (1.f / 60.f)));
        }

        life = randomIntRangeInclusive_Metropolis(3, 6);
        if (func_19D650() & 2) {
            tint = 0xff7f40;
            alpha = 64;
        } else {
            tint = 0xff4040;
            alpha = 96;
        }

        __asm__ ("" : : "r"(tint));
        particle = vaPartType2cSpawnFadeScaleLifetime_Metropolis(
            pos, velocity, life, alpha, tint, spin, 63000.0039f, 10000.f, 1.f, 0.f, 0.f);
        storeLoadedSumXYZ(pos, pos, step);
        /* Keep the two frame constants available across iterations. */
        __asm__ ("" : : "r"(player), "r"(velocity), "r"(64), "r"(72));
        if (particle) {
            particle[2] = D_00292FD8.spark[0];
            if (alpha == 64) {
                particle[3] = 72;
            } else {
                particle[3] = 68;
            }
        }
    }

    if (shot->age < 60 && randomIntMod_Metropolis(2)) {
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
