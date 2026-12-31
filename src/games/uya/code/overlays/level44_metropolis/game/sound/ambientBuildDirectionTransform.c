// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

static inline float magnitude(float value)
{
    __asm__ ("abs.s %0,%0" : "+f"(value));
    return value;
}

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const float *matrix);
extern float D_00249FC0[4];
extern void trackSetPendingSelection_Metropolis(int track, int selection);

void ambientBuildDirectionTransform_Metropolis(unsigned char *moby)
{
    int *state = *(int **)(moby + 8);
    float local[2][4] __attribute__((aligned(16)));
    UyaQuadword delta;

    /* The first float supplies the displacement for a full listener vector load. */
    __asm__ ("lqc2 %0,%1" : "=j"(delta) : "m"(D_00249FC0[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector((float *)(moby + 64))));
    storeVector(local[0], delta);
    local[0][3] = 0;
    vecTransformByMatrix3_Metropolis(local[1], local[0], (const float *)(moby + 80));

    /* Latch entry and choose the track only on the first frame outside. */
    if (magnitude(local[1][0]) <= 1.0f && magnitude(local[1][1]) <= 1.0f &&
        magnitude(local[1][2]) <= 1.0f) {
        state[2] = 1;
    } else if (state[2]) {
        if (local[1][0] < 0.0f)
            trackSetPendingSelection_Metropolis(state[1], state[4]);
        else
            trackSetPendingSelection_Metropolis(state[0], state[3]);
        state[2] = 0;
    }
}
