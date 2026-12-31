// shelf-compile-profile: g8_opt_stack_vu0_fpu2_divsteps_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[88];
    void *player;
    float scale;
} Shot;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 pad1[72];
    Shot *shot;
} Moby;

typedef struct {
    u8 pad[33];
    signed char index;
    short pad1;
    float length;
    u8 pad2[88];
} Config;

extern Config D_003BA090[];
extern float D_00242AB0;
extern int playerHasWeaponUpgradeBit_Metropolis(void *, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern void randomScatterVectorSmall_Metropolis(float *, float, float);
extern u8 *spawnImpact(float *, float *, int, unsigned, int, int, int, float, float, float, int)
    __asm__("vaPartType55SpawnRepeatedOffsetBurst_Metropolis");

void miniRocketTubeShotEmitImpactParticles_Metropolis(Moby *obj, float *impact, int mode)
{
    Shot *p = obj->shot;
    Vector start, current, direction, pos, step;
    Config *cfg;
    int count, i;
    float length;

    *(UyaQuadword *)start = *(UyaQuadword *)impact;
    impact = start;
    __asm__ ("" : "+r"(impact));
    if (playerHasWeaponUpgradeBit_Metropolis(p->player, 4))
        cfg = &D_003BA090[D_003BA090[4].index];
    else {
        cfg = D_003BA090;
        __asm__ ("" : "+r"(cfg));
        cfg += 4;
    }

    length = cfg->length * (1.0f / 60.0f);
    count = (int)(length / 0.1f);
    switch (mode) {
    case 2:
        count = (int)(count * 0.6f);
        break;
    case 3:
        count = (int)(count * 0.3f);
        break;
    }

    /* Both divisions precede the count check in retail. */
    *(UyaQuadword *)current = *(UyaQuadword *)impact;
    storeLoadedDifferenceXYZ(direction, obj->pos, impact);
    vecNormalizeToLength_Metropolis(direction, direction, length / count);
    vecScale_Metropolis(step, direction, 1.0f / count);

    for (i = 0; i < count; ++i) {
        float size = randomFloatRange_Metropolis(0.1f, 0.3f) * p->scale;
        int spin = randomIntMod_Metropolis(255);

        randomScatterVectorSmall_Metropolis(pos, 0.0f, 0.1f);
        {
            register UyaQuadword base __asm__("vf1") = loadVector(current);
            register UyaQuadword sum __asm__("vf2") = loadVector(pos);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(base));
            storeVector(pos, sum);
        }
        spawnImpact(pos, &D_00242AB0, 15, 0x80ffffff, spin, 32, 0,
                    size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        storeLoadedSumXYZ(current, current, step);
    }
}
