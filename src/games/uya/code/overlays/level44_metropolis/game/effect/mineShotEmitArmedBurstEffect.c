// shelf-compile-profile: g8_opt_stack_vu0_minesparks_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x20
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
} Moby;

typedef struct { // 0x30
    /* 0x00 */ char pad[44];
    /* 0x2c */ unsigned char *data;
} Bank;

extern Bank D_00292FD8;
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vaPartType40SpawnMoveFrameCull_Metropolis(float *, float *, int, unsigned int,
        unsigned int, int, float, float, float);
extern int colorLerpFuncWrapper_Metropolis(int, int, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int packRgbBytesMaybeSwap_Metropolis(int, int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType0fSpawnColorLerpMoveSpin_Metropolis(float *, float *, int, int, int, int, int, int, int, float);

void mineShotEmitArmedBurstEffect_Metropolis(Moby *moby)
{
    Vector raised, probe, pos, motion;
    float distance;
    register float ground __asm__("$f24");
    register int count __asm__("$2");
    register int sparks __asm__("$22");
    register float half __asm__("$f20") = .5f;

    *(UyaQuadword *)raised = *(UyaQuadword *)moby->pos;
    raised[2] += 3.5f;
    __asm__ ("" : "+f"(half));
    ground = collSampleRaisedPointLineHit_Metropolis(raised, 0, 0, half);
    *(UyaQuadword *)probe = *(UyaQuadword *)moby->pos;
    probe[3] = 1.f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(probe, &distance, 64.f) < 0)
        return;

    /* Distant bursts use half the moving particles and one quarter of the sparks. */
    count = 100;
    sparks = 20;
    if (distance >= 1024.f) {
        count = 50;
        sparks = 5;
    }
    __asm__ ("" : "+r"(count), "+r"(sparks));

    if (count) {
        register int i __asm__("$16") = count;
        register int fire __asm__("$18") = 0x167f6000;
        register int smoke __asm__("$17") = 0x7f6000;
        register float *p __asm__("$19") = pos;
        register float *v __asm__("$20") = motion;
        float lift = half;
        __asm__ ("" : "+f"(lift));
        __asm__ ("" : "+r"(i));
        __asm__ ("" : "+r"(fire), "+r"(smoke), "+r"(p), "+r"(v));

        do {
            float radius, angle, size;

            *(UyaQuadword *)motion = 0;
            motion[0] = randomFloatRange_Metropolis(-.012500001f, .012500001f);
            motion[1] = randomFloatRange_Metropolis(-.012500001f, .012500001f);
            motion[2] = randomFloatRange_Metropolis(.06666667f, .26666668f);
            *(UyaQuadword *)pos = *(UyaQuadword *)motion;

            radius = randomFloatRange_Metropolis(0.f, .35f);
            angle = randomAngleRadians_Metropolis();
            motion[0] = vaFastCosf_Metropolis(angle) * radius;
            motion[1] = vaFastSinf_Metropolis(angle) * radius;
            motion[2] = 0.f;
            storeLoadedSumXYZ(motion, motion, moby->pos);
            motion[2] = ground + lift;
            {
                register float step __asm__("$f1") = .016666668f;
                __asm__ ("" : "+f"(step));
                pos[2] -= radius * step * 8.f;
            }
            size = randomFloatRange_Metropolis(.35f, 1.25f);
            vaPartType40SpawnMoveFrameCull_Metropolis(v, p, 0, fire | 96, smoke | 96,
                    1, size, ground, .0055555557f);
        } while (--i);
    }

    if (sparks) {
        int i = sparks;
        register int green __asm__("$3") = 96;
        register int blue __asm__("$2") = 127;
        int dark = 0x3f3000;
        int red = 48;
        float *v = motion;
        int light;
        Bank *bank = &D_00292FD8;
        __asm__ ("" : "+r"(bank));
        __asm__ ("" : "+r"(green), "+r"(blue));
        light = (blue << 16) | ((green << 8) | 0x7f000000);
        __asm__ ("" : "+r"(light), "+r"(v), "+r"(dark), "+r"(red));

        do {
            int start, end, life;
            float size;

            start = colorLerpFuncWrapper_Metropolis(0x7f000000, light | 96, randomFloatRange_Metropolis(.25f, 1.f));
            end = colorLerpFuncWrapper_Metropolis(0, dark | red, randomFloatRange_Metropolis(.5f, 1.f));
            motion[0] = randomFloatRange_Metropolis(-3.f, 3.f);
            motion[1] = randomFloatRange_Metropolis(-3.f, 3.f);
            motion[2] = randomFloatRange_Metropolis(.06666667f, .23333335f);

            vecNormalizeToLength_Metropolis(v, v, randomFloatRange_Metropolis(1.5f, 3.f) * .016666668f);
            motion[2] = randomFloatRange_Metropolis(3.f, 6.f) * .016666668f;
            *(UyaQuadword *)pos = *(UyaQuadword *)moby->pos;
            pos[2] = ground;

            start = packRgbBytesMaybeSwap_Metropolis(start, 0);
            end = packRgbBytesMaybeSwap_Metropolis(end, 0);
            size = randomFloatRange_Metropolis(31500.002f, 52500.f);
            life = randomIntRangeInclusive_Metropolis(90, 150);
            vaPartType0fSpawnColorLerpMoveSpin_Metropolis(pos, v, start, end, life, 1,
                    *bank->data, -1, 0, size);
        } while (--i);
    }
}
