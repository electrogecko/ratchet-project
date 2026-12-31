// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB5E8

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int vaCollLineFix_Metropolis(float *start, float *end, int mask, void *ignore, int flags);
extern int D_001DB5E8;
extern float D_0025BA20[4];

int mineShotProjectMovementWithCollision_Metropolis(const unsigned char *shot, float *out, const float *position)
{
    float ray[3][4] __attribute__((aligned(16)));
    const unsigned char *state = *(const unsigned char *const *)(shot + 104);

    /* Project both ends from the same position before publishing the result. */
    *(UyaQuadword *)ray[2] = *(const UyaQuadword *)(state + 32);
    vecScale_Metropolis(ray[0], ray[2], -30.0f);
    storeLoadedSumXYZ(ray[0], ray[0], position);
    vecScale_Metropolis(ray[1], ray[2], 0.5f);
    storeLoadedSumXYZ(ray[1], ray[1], position);
    if (vaCollLineFix_Metropolis(ray[1], ray[0], D_001DB5E8 | 2, 0, 0)) {
        *(UyaQuadword *)out = *(const UyaQuadword *)D_0025BA20;
        return 1;
    } else {
        *(UyaQuadword *)out = *(const UyaQuadword *)position;
        return 0;
    }
}
