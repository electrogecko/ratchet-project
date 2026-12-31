#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int weaponPickupHasFixedWeaponId_Metropolis(void *moby);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *moby);
extern int D_0039A670[][2];
extern void vecScale_Metropolis(float *out, const float *src, float scale);

extern int D_002412AC;
extern float D_001DC038, D_001DC03C;
extern int D_001DC044, D_001DC040;
extern int vaColorLerpFunc_Metropolis(int color, int end, float blend);
extern void *vaPartType3bSpawnFollowedLifetime_Metropolis(float *, int, unsigned char, int, int, int, int, int, float);

static inline float absolute(float value)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

void weaponPickupUpdateLinkedHeldVisual_Metropolis(unsigned char *moby)
{
    float pos[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int i;
    register int index __asm__("$3");
    register int (*table)[2] __asm__("$2");
    register int *colors __asm__("$18");
    register unsigned char *state __asm__("$16") = *(unsigned char **)(moby + 104);

    if (weaponPickupHasFixedWeaponId_Metropolis(moby))
        index = *(int *)(state + 124);
    else if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby))
        index = *(int *)(state + 128);
    else
        return;

    /* Load the color table as a single address before scaling the index. */
    __asm__ volatile ("la %0,%1" : "=r"(table) : "i"(D_0039A670) : "memory");
    colors = (int *)(((unsigned int)index * sizeof(*table)) + (unsigned int)table);

    if (*(float **)(state + 120)) {
        vecScale_Metropolis(pos, *(float **)(state + 120), 0.0009765625f);
    } else {
        *(UyaQuadword *)offset = *(UyaQuadword *)(moby + 224);
        vecNormalizeToLength_Metropolis(offset, offset, 0.75f);
        {
            UyaQuadword point, delta;
            __asm__ volatile ("lqc2 %0,%1" : "=j"(delta) : "m"(*(UyaQuadword *)offset));
            __asm__ volatile ("lqc2 %0,%1" : "=j"(point) : "m"(*(UyaQuadword *)(moby + 16)));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(delta));
            storeVector(pos, point);
        }
    }

    for (i = 0; i < 4; ++i) {
        int tick = 255 - ((D_002412AC + i * 20) & 255);
        int color = vaColorLerpFunc_Metropolis(
            colors[0], colors[1], absolute(0.5f - tick / 255.0f));
        int phase = (unsigned char)D_002412AC;
        float size = (D_001DC038 + i * D_001DC03C) *
                     (*(float *)(moby + 44) / *(float *)(*(unsigned char **)(moby + 36) + 36));

        /* The second pair runs at twice the rate. Reverse each odd phase. */
        if (i & 2)
            phase *= 2;
        if (i & 1)
            phase = 255 - phase;
        vaPartType3bSpawnFollowedLifetime_Metropolis(pos, color, phase, D_001DC044, D_001DC040, 2, 0, 0, size);
    }
}
