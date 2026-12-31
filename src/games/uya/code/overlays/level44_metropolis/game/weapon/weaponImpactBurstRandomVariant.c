// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern struct { u8 pad[16]; u8 *normal; u8 rest[368]; u8 *alt; } D_00292FD8;
extern int randomIntMod_Metropolis(int);
extern void func_00427560(int *, int *, int *, int *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType7fSpawnColorMoveFall_Metropolis(float *, float *, int, int, int, int, float, float, float, int);

void weaponImpactBurstRandomVariant_Metropolis(u8 *obj, float *pos, int life, int count, int variant, float *direction,
        float speed, float size, float end, float fall, float spread)
{
    float velocity[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int first, second, special;
    u8 *p = *(u8 **)(obj + 104);
    int alpha = p[189];
    int rare = !randomIntMod_Metropolis(3);
    int opacity = 127;

    if (rare) {
        variant = 4;
        size *= .7f;
        end *= .7f;
        opacity = 48;
    }
    func_00427560(&variant, &first, &second, &special);
    if (!p[190]) {
        vecNormalizeToLength_Metropolis(velocity, direction, speed * (1.0f / 60.0f));
    } else {
        fall = 0;
        clearQuadword(velocity);
    }

    *(UyaQuadword *)axis = 0;
    axis[0] = 1;

    if (count <= 0)
        return;

    do {
        int color;
        u8 *particle;

        /* The next particle starts with the preceding velocity. */
        if (!p[190]) {
            vecScale_Metropolis(offset, axis, randomFloatRange_Metropolis(.2f, spread) * (1.0f / 60.0f));
            {
                UyaQuadword x, y;
                __asm__ volatile ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)offset));
                __asm__ volatile ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)velocity));
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
                storeVector(velocity, x);
            }
        }

        color = randomIntMod_Metropolis(2) ? second : first;
        if (rare)
            color |= opacity << 24;
        else
            color |= p[188] << 24;
        if (obj[32] == 2)
            alpha = 0;

        particle = vaPartType7fSpawnColorMoveFall_Metropolis(
            pos, velocity, life, randomIntRangeInclusive_Metropolis(-2, 2), color,
            color & ((alpha << 24) | 0xffffff),
            size * *(float *)(p + 184) * 210000.0f, end * *(float *)(p + 184) * 210000.0f, fall, 0);
        if (particle) {
            particle[2] = rare ? D_00292FD8.alt[4] : D_00292FD8.normal[0];
            particle[3] = 68;
        }
    } while (--count);
}
