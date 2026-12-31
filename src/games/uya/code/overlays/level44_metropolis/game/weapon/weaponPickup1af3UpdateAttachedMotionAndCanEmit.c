// shelf-compile-profile: g16_opt_stack_vu0_fpu2_orbit_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef int (*GetOwner)(u8 *);

typedef struct {
    char pad[68];
    short ticks[4];
    int gap;
    float phase[4];
} Orbit;

extern Vector D_00249FC0;
extern float D_00246B30[4], D_00246B40[4], D_00246B50[4];
extern u8 *D_00292FD8[];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern u8 *spawnOrbitPart(float *, int, int, float, int, int, int, int, int)
    __asm__("vaPartType3bSpawnFollowedLifetime_Metropolis");

static inline float absolute(float value)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

int weaponPickup1af3UpdateAttachedMotionAndCanEmit_Metropolis(u8 *obj, u8 *player)
{
    Vector pos, step;
    Orbit *p = *(Orbit **)(obj + 104);
    float z;
    int i, emit;

    {
        register UyaQuadword start __asm__("vf1");
        UyaQuadword offset;
        unsigned high;

        __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00249FC0));
        __asm__ ("lqc2 %0,%%lo(%1)(%2)" : "=j"(start) : "i"(D_00249FC0), "r"(high));
        offset = loadVector((float *)(obj + 16));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(start) : "j"(offset));
        storeVector(pos, start);
    }

    vecNormalizeToLength_Metropolis(pos, pos, -.3f);
    vecNormalizeToLength_Metropolis(step, pos, .1f);
    {
        UyaQuadword src = loadVector((float *)(obj + 16));
        UyaQuadword v = loadVector(pos);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(src));
        storeVector(pos, v);
    }

    /* Reset the height for each active slot while advancing X and Y. */
    z = pos[2];
    emit = 0;

    for (i = 0; i < 4; i++) {
        if (!vaFastDecTimeShort_Metropolis(&p->ticks[i])) {
            register int angle __asm__("$16");
            int color;
            register int alpha __asm__("$17");
            int rgb;
            float t, size;
            u8 *part;

            if (p->ticks[i] > 48)
                emit = 1;

            p->phase[i] += D_00246B30[i];
            if (p->phase[i] >= 255.f)
                p->phase[i] -= 255.f;
            else if (p->phase[i] <= 0.f)
                p->phase[i] += 255.f;

            color = vaColorLerpFunc_Metropolis(0x407f2020, 0x107f2020,
                absolute(.5f - (255 - p->ticks[i]) / 255.f));
            t = 1.f - p->ticks[i] / 90.f;
            pos[2] = z + D_00246B50[i];
            size = D_00246B40[i];

            alpha = color >> 24;
            rgb = color & 0xffffff;
            alpha = (int)(alpha * (1.f - t)) << 24;
            color = alpha | rgb;

            angle = (u8)p->phase[i];
            part = spawnOrbitPart(pos, color, angle,
                size * t, 53, 0, 2, 1, (*(GetOwner **)(player + 20))[4](player));
            if (part)
                part[2] = D_00292FD8[62][0];

            angle = (u8)p->phase[i];
            part = spawnOrbitPart(pos, alpha | 0xffffff, angle,
                size * (t * .7f), 53, 0, 2, 1, (*(GetOwner **)(player + 20))[4](player));
            if (part)
                part[2] = D_00292FD8[62][0];

            storeLoadedSumXYZ(pos, pos, step);
        }
    }

    return emit;
}
