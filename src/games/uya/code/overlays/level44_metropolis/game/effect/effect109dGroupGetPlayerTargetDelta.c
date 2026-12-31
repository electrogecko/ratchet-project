// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_keep_g8
// shelf-hoist-only: D_001DBE7C

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float D_001DBE7C;

int effect109dGroupGetPlayerTargetDelta_Metropolis(const unsigned char *player, const unsigned char *target, float *out)
{
    float delta[2][4] __attribute__((aligned(16)));
    const float *position = (const float *)(target + 0x10);
    if (vecDistance3_Metropolis(position, *(float *const *)(player + 0x2524) + 4) < D_001DBE7C) {
        storeLoadedDifferenceXYZ(delta[1], position, *(float *const *)(player + 0x2524) + 4);
        *(UyaQuadword *)delta[0] = *(UyaQuadword *)delta[1];
        out[0] = -delta[0][0];
        out[1] = -delta[0][1];
        out[2] = 0.0f;
        vecNormalizeToLength_Metropolis(out, out, 1.0f);
        return 1;
    }
    return 0;
}
