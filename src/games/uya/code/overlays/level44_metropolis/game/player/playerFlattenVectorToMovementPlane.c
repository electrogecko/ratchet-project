// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void playerFlattenVectorToMovementPlane_Metropolis(const unsigned char *player, float *out, const float *src)
{
    float normal[4] __attribute__((aligned(16)));
    const float *axis;

    switch (player[0x1A06]) {
    case 0:
        *(UyaQuadword *)out = *(const UyaQuadword *)src;
        out[2] = 0.0f;
        break;
    case 1:
        vecNormalizeToLength_Metropolis(normal, (const float *)(player + 0x230), 1.0f);
        vecScale_Metropolis(normal, normal, vecDot3_Metropolis(normal, src));
        subtractOffset(out, src, normal);
        break;
    case 2:
        axis = (const float *)(player + 0x250);
        vecScale_Metropolis(normal, axis, vecDot3_Metropolis(axis, src));
        subtractOffset(out, src, normal);
        break;
    }
}
