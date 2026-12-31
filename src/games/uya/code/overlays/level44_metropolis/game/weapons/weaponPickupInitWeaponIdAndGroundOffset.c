// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int weaponPickupIsOClass1af2_Metropolis(void *);
extern int weaponPickupMapOClassToWeaponId_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);
extern unsigned char D_25BA00[];

void weaponPickupInitWeaponIdAndGroundOffset_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 104);
    float ray[2][4] __attribute__((aligned(16)));
    float *position = (float *)(moby + 16);

    if (!weaponPickupIsOClass1af2_Metropolis(moby)) {
        float *up = (float *)(moby + 224);

        /* Trace from just above the pickup down its local up axis. */
        vecNormalizeToLength_Metropolis(ray[0], up, 0.5f);
        {
            UyaQuadword pos = loadVector(position);
            UyaQuadword start = loadVector(ray[0]);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(start) : "j"(pos));
            storeVector(ray[0], start);
        }
        vecNormalizeToLength_Metropolis(ray[1], up, -20.0f);
        storeLoadedSumXYZ(ray[1], ray[1], position);

        if (vaCollLineFix_Metropolis(ray[0], ray[1], 34, 0, 0)) {
            unsigned char *hit = D_25BA00;
            if (!*(int *)(hit + 24))
                *(UyaQuadword *)position = *(UyaQuadword *)(hit + 32);
        }
    }
    *(int *)(state + 124) = weaponPickupMapOClassToWeaponId_Metropolis(*(short *)(moby + 170));
}
