// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC420 D_001DC424 D_001DC42C D_001DC430

#include "metropolis_vector.h"

typedef unsigned char u8;
extern struct { u8 pad[364]; u8 *normal; u8 gap[20]; u8 *alt; } D_00292FD8;
extern float D_001DC420, D_001DC424;
extern u8 D_001DC42C;
extern int D_001DC430;
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern u8 *vaPartType55SpawnRepeatedOffsetBurst_Metropolis(float *, float *, int, int, int, int, float, float, float, int, int);
extern u8 *vaPartType7fSpawnColorMoveFall_Metropolis(float *, float *, int, int, int, int, float, float, float, int);
extern void effectTargetListEmitterSpawnGroundFlash_Metropolis(float *);
extern void func_004285F0(float *);

void weaponImpactBurstEmitDebrisSpray_Metropolis(float *pos, float *dir, int life, int flash, int sparks, int count, int range, int variant,
        float height, float size, float fall)
{
    float sphere[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float limit = 128.0f;

    *(UyaQuadword *)sphere = *(UyaQuadword *)pos;
    sphere[3] = size * 2.f;
    if (range > 64)
        limit = range;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(sphere, 0, limit) < 0)
        return;

    if (count > 0) {
        int n = count;
        do {
            u8 *part;
            UyaQuadword value, offset, result;

            randomScatterVectorWide_Metropolis(point, size * .15f, size * .4f);
            value = loadVector(point);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(loadVector(pos)));
            offset = loadVector(dir);
            storeVector(point, value);

            /* Keep the zero w lane when adding the direction. */
            clearQuadword(velocity);
            __asm__ volatile ("" ::: "memory");
            result = loadVector(velocity);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(offset));
            storeVector(velocity, result);

            if (!variant || randomIntMod_Metropolis(variant)) {
                part = vaPartType55SpawnRepeatedOffsetBurst_Metropolis(
                    point, velocity, life, 0x808080,
                    randomIntRangeInclusive_Metropolis(-5, 5), D_001DC42C,
                        D_001DC420 * size * 210000.f, D_001DC424 * size * 210000.f,
                        randomFloatRange_Metropolis(fall * (1.f/3600), -2.f/3600), 0, 0);
                if (part) {
                    part[9] = (range >> 5) * 16 + 2;
                    if (!variant && randomIntMod_Metropolis(D_001DC430)) {
                        part[2] = D_00292FD8.normal[0];
                        part[3] = 72;
                    } else {
                        part[2] = D_00292FD8.normal[4];
                        part[3] = randomIntMod_Metropolis(4) ? 68 : 72;
                    }
                }
            } else {
                u8 *alt;

                /* This reduction also affects subsequent particles. */
                size *= .8f;
                alt = vaPartType7fSpawnColorMoveFall_Metropolis(
                    point, velocity, life, randomIntRangeInclusive_Metropolis(-1, 2),
                    0x7f407fff, 0x407fff,
                    D_001DC424 * size * 210000.f, D_001DC424 * size * 210000.f,
                    randomFloatRange_Metropolis(fall * 1.5f, fall), 0);
                if (alt) {
                    alt[9] = (range >> 5) * 16 + 2;
                    alt[2] = D_00292FD8.alt[3];
                }
            }
        } while (--n);
    }

    if (height == -100000.f || height + 2.f < pos[2]) {
        if (flash && !randomIntMod_Metropolis(10 - flash))
            effectTargetListEmitterSpawnGroundFlash_Metropolis(pos);
        if (sparks && !randomIntMod_Metropolis(20 - sparks))
            func_004285F0(pos);
    }
}
