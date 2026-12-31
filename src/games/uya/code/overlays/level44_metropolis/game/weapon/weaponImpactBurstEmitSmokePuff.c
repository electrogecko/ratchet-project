// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC3A4 D_001DC3A8

#include "metropolis_vector.h"

typedef unsigned char u8;
extern struct { u8 pad[388]; u8 *textures; } D_00292FD8;
extern int D_0024145C;
extern int D_001DC3A4, D_001DC3A8;
extern void randomScatterVectorSmall_Metropolis(float *, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(float *, float *, int, int, int, int, int, float, float, float, int);

void weaponImpactBurstEmitSmokePuff_Metropolis(u8 *obj, float *pos)
{
    u8 *p = *(u8 **)(obj + 104);
    float velocity[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int i;

    for (i = 1; i >= 0; i--) {
        int color;
        float speed, size, fall;
        u8 *particle;
        float step = 1.0f / 60.0f;
        float factor = 3.5f;
        register float upper __asm__("$f13") = 2.5f / 60.0f;
        register float *out __asm__("$4") = velocity;

        /* Preserve argument setup across the call delay slots. */
        __asm__ ("" : : "f"(upper), "r"(out));
        randomScatterVectorSmall_Metropolis(out, step, upper);
        speed = *(float *)(p + 164);
        if (!p[190]) {
            register float z __asm__("$f20") = __builtin_fabsf(velocity[2]);
            register float high __asm__("$f13") = speed * 5.25f;
            __asm__ ("" : : "f"(z), "f"(high));
            velocity[2] = z + randomFloatRange_Metropolis(speed * factor, high) * step;
        } else {
            vecScale_Metropolis(offset, (float *)p, randomFloatRange_Metropolis(speed * factor, speed * 5.25f) * step);
            {
                UyaQuadword x, y;
                __asm__ volatile ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)offset));
                __asm__ volatile ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)velocity));
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
                storeVector(velocity, x);
            }
        }

        size = randomFloatRange_Metropolis(0.06f, 0.22f);
        fall = 15.6f;
        color = randomIntMod_Metropolis(3) ? D_001DC3A8 : D_001DC3A4;
        switch (D_0024145C) {
        case 32:
            color = randomIntMod_Metropolis(3) ? 0x364e4e : 0x688383;
            fall = *(float *)(p + 168);
            break;
        case 41:
            color = randomIntMod_Metropolis(3) ? 0x605129 : 0x5a523e;
            break;
        case 42:
            color = randomIntMod_Metropolis(3) ? 0x263438 : 0x273538;
            break;
        }

        particle = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
            pos, velocity, randomIntRangeInclusive_Metropolis(90, 150), color, -2, 127, 127,
            size * 210000.0f, size * 210000.0f, fall * (1.0f / 3600.0f), 0);
        if (particle) {
            particle[2] = D_00292FD8.textures[10 + randomIntMod_Metropolis(3)];
            particle[3] = 68;
        }
    }
}
