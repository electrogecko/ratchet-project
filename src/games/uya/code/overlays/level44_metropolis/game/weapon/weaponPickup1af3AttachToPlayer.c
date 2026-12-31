// shelf-compile-profile: g8_opt_stack_vu0_singleloop_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern void vecScale_Metropolis(float *, float *, float);
extern void effectMotionOffsetAlongAxis_Metropolis(float *, float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);

static inline void copy3(float *dest, float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

void weaponPickup1af3AttachToPlayer_Metropolis(u8 *obj, u8 *player)
{
    u8 *data = *(u8 **)(obj + 104);
    Vector side, rotated, delta, target, normal, half, velocity;
    int i;

    *(u8 **)(data + 76) = player;
    obj[32] = 3;
    *(short *)(data + 64) = 300;

    vecScale_Metropolis(target, (float *)(player + 592), -0.75f);
    storeLoadedSumXYZ(target, (float *)(player + 160), target);
    vecScale_Metropolis(side, (float *)(player + 592), -5.0f);
    {
        register UyaQuadword end __asm__("vf2"), start __asm__("vf1");
        /* Load the target before the pickup position and keep the difference in vf2. */
        __asm__ ("lqc2 %0,%1" : "=j"(end) : "m"(*(UyaQuadword *)target));
        __asm__ ("lqc2 %0,%1" : "=j"(start) : "m"(*(UyaQuadword *)(obj + 16)));
        __asm__ ("" : "+j"(end), "+j"(start));
        __asm__ ("vsub.xyz %0,%0,%2\n\tsqc2 %0,%1"
                 : "+j"(end), "=m"(*(UyaQuadword *)delta) : "j"(start));
    }

    effectMotionOffsetAlongAxis_Metropolis((float *)(obj + 16), delta, delta, 0.5f);
    vecCross_Metropolis(normal, delta, side);
    vecCross_Metropolis(side, normal, delta);
    vecRotateAroundAxis_Metropolis(side, side, delta, -1.57079637f);
    vecNormalizeToLength_Metropolis(side, side, 5.0f);
    vecScale_Metropolis(half, delta, 0.5f);

    obj[48] = 255;
    for (i = 0; i < 4; i++) {
        u8 **slot = (u8 **)(data + 48) + i;
        u8 *child = *slot;
        u8 *trail = (u8 *)((unsigned int)child + 32);
        register float *src __asm__("$5") = side;
        register float *axis __asm__("$6") = delta;

        if (child) {
            vecRotateAroundAxis_Metropolis(rotated, src, axis, i * 0.44854963f);
            storeLoadedSumXYZ(velocity, half, rotated);
            copy3((float *)(child + 36), velocity);
            copy3((float *)(child + 48), (float *)(*slot + 16));
            *(short *)(trail + 30) = *(short *)(trail + 28) =
                randomIntRangeInclusive_Metropolis(20, 80);
        }
    }
}
