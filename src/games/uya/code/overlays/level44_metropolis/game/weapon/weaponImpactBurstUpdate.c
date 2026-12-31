// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC3AC D_001DC3B0 D_001DC3B4 D_001DC3B8 D_001DC3BC D_001DC3C0 D_001DC3C4 D_001DC3C8 D_001DC3CC D_001DC3D0 D_001DC3D4 D_001DC3D8 D_001DC3DC D_001DC3E0 D_001DC3E4 D_001DC3E8 D_001DC3EC D_001DC3F0 D_001DC3F4 D_001DC3F8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    float normal[4], axis[4], points[8][4];
    float radius, speed, fall;
    short first, second;
    int timer, flags;
    float size;
    u8 alpha, fade, directed;
} Impact;

extern int D_001DC3AC, D_001DC3B0, D_001DC3B4;
extern float D_001DC3B8, D_001DC3BC, D_001DC3C0, D_001DC3C4, D_001DC3C8;
extern int D_001DC3CC;
extern float D_001DC3D0, D_001DC3D4, D_001DC3D8, D_001DC3DC;
extern float D_001DC3E0, D_001DC3E4, D_001DC3E8;
extern u8 D_001DC3EC;
extern int D_001DC3F0, D_001DC3F4, D_001DC3F8;

extern void weaponImpactBurstInitializePoints_Metropolis(u8 *);
extern void sharedEffectBurstCreate_Metropolis(float, float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int randomIntMod_Metropolis(int);
extern void weaponImpactBurstEmitSmokePuff_Metropolis(u8 *, float *);
extern void weaponImpactBurstEmitCoreParticles_Metropolis(u8 *, float *);
extern void weaponImpactBurstEmitParticleArc_Metropolis(u8 *, float *, int, int, int, float *, float, float, float, float, float, float, float);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vecCross_Metropolis(float *, float *, float *);
extern void matrixExtractEulerLikeRotation_Metropolis(float *, float *);
extern float randomFloatRange_Metropolis(float, float);
extern u8 *effectOClass0307Create_Metropolis(float *, float *, float, float, int);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern void vaMobyDeleteFunc_Metropolis(u8 *);

void weaponImpactBurstUpdate_Metropolis(u8 *obj)
{
    Impact *p = *(Impact **)(obj + 104);
    int i;

    switch (obj[32]) {
    case 0:
        weaponImpactBurstInitializePoints_Metropolis(obj);
        if (!(p->flags & 64))
            sharedEffectBurstCreate_Metropolis(
                .45f, (float *)(obj + 16), 0, 2, 0, 5, 0, 0, 2, 0, 1, 0, 0, 0, 0, 0x1010000, 0,
                0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
                0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0.f, 0.f, 2.f);
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        p->timer = D_001DC3AC;
        break;

    case 1: {
        float *point;
        register int *timer __asm__("$18");

        i = 0;
        timer = &p->timer;
        point = p->points[0];
        for (; i < 8; i++, point += 4) {
            float scale, spread;
            if (i < 3 && !randomIntMod_Metropolis(D_001DC3B4) &&
                (!(p->flags & 64) || !randomIntMod_Metropolis(2))) {
                weaponImpactBurstEmitSmokePuff_Metropolis(obj, point);
                weaponImpactBurstEmitCoreParticles_Metropolis(obj, point);
            }

            scale = D_001DC3C0;
            spread = 2.f;
            if (p->directed) {
                scale *= .7f;
                spread = .5f;
            }
            if (!(p->flags & 8) && !randomIntMod_Metropolis(2))
                weaponImpactBurstEmitParticleArc_Metropolis(
                    obj, point, p->first, 2, 3, p->normal,
                    D_001DC3B8, D_001DC3BC, scale, spread, .8f, p->fall * D_001DC3C8, D_001DC3C4);
        }
        if (vaFastDecTimeInt_Metropolis(timer)) {
            mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
            p->timer = D_001DC3B0;
        }
        break;
    }

    case 2: {
        register int i __asm__("$16");
        float scale;
        register int *timer __asm__("$18");

        /* Spawn the oriented effect only during the first four ticks. */
        if (p->timer > D_001DC3B0 - 4) {
            float matrix[16] __attribute__((aligned(16)));
            float angles[4] __attribute__((aligned(16)));
            u8 *effect;
            float *basis = matrix;

            *(UyaQuadword *)(matrix + 8) = *(UyaQuadword *)p->normal;
            *(UyaQuadword *)matrix = *(UyaQuadword *)p->axis;
            vecCross_Metropolis(matrix + 4, basis, matrix + 8);
            clearQuadword(matrix + 12);
            matrixExtractEulerLikeRotation_Metropolis(basis, angles);
            effect = effectOClass0307Create_Metropolis(
                (float *)(obj + 16), angles,
                randomFloatRange_Metropolis(D_001DC3E0, D_001DC3E4) * p->size, D_001DC3E8, D_001DC3EC);
            if (effect)
                mobySetColorRgb_Metropolis(effect, D_001DC3F0, D_001DC3F4, D_001DC3F8);
        }

        scale = D_001DC3D8;
        if (p->directed)
            scale *= 1.35f;
        timer = &p->timer;
        for (i = 7; i >= 0; i--) {
            if (randomIntMod_Metropolis(D_001DC3CC))
                continue;
            if (randomIntMod_Metropolis(2))
                weaponImpactBurstEmitParticleArc_Metropolis(
                    obj, (float *)(obj + 16), p->second, 2, 3, p->normal,
                    D_001DC3D0, D_001DC3D4, scale, .25f, p->speed, p->fall, D_001DC3DC);
            else
                weaponImpactBurstEmitParticleArc_Metropolis(
                    obj, (float *)(obj + 16), p->second, 2, 3, p->normal,
                    D_001DC3D0, D_001DC3D4, scale, .5f, p->speed * .75f, p->fall, D_001DC3DC);
        }
        if (vaFastDecTimeInt_Metropolis(timer))
            mobySetStateAndRememberPrevious_Metropolis(obj, 4, -1);
        break;
    }

    case 3:
        break;

    case 4:
        vaMobyDeleteFunc_Metropolis(obj);
        break;
    }
}
