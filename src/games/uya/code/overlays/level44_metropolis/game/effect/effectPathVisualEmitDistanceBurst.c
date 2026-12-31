// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC240 D_001DC244

#include "metropolis_quadword.h"

extern float D_001DC240, D_001DC244;
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, float *, float);
extern void sharedEffectBurstCreate_Metropolis(float, float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float);

void effectPathVisualEmitDistanceBurst_Metropolis(float *pos, int unused, int color, float scale)
{
    float sphere[4] __attribute__((aligned(16)));
    float distance;

    *(UyaQuadword *)sphere = *(UyaQuadword *)pos;
    sphere[3] = .5f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(sphere, &distance, 96.f) <= 0)
        return;

    /* The probe reports squared distance. */
    if (distance < D_001DC240 * D_001DC240) {
        sharedEffectBurstCreate_Metropolis(
            scale * .4f, pos, 0, 5, 0, 5, 5, 0, 0,
            0, 0, 0, 0, 0, 0, 0x10000, 0,
            color, color, color, color, color, color, color, color, color, 0, 0.f, 0.f, 0.f);
    } else if (distance < D_001DC244 * D_001DC244) {
        sharedEffectBurstCreate_Metropolis(
            scale * .4f, pos, 0, 2, 0, 0, 3, 0, 0,
            0, 0, 0, 0, 0, 0, 0x10000, 0,
            color, color, color, color, color, color, color, color, color, 0, 0.f, 0.f, 0.f);
    } else {
        sharedEffectBurstCreate_Metropolis(
            scale * .4f, pos, 0, 0, 0, 0, 2, 0, 0,
            0, 0, 0, 0, 0, 0, 0x10000, 0,
            color, color, color, color, color, color, color, color, color, 0, 0.f, 0.f, 0.f);
    }
}
