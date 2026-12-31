// shelf-compile-profile: g8_opt_stack_vu0_nosplit_ps2eeas

#include "metropolis_vector.h"

extern float vecDot3_Metropolis(const float *a, const float *b);
extern float D_0025BA20[4];

int cameraCandidateBehindFocus_Metropolis(const unsigned char *camera, int mode, const float *candidate)
{
    float delta[4] __attribute__((aligned(16)));

    if (mode == 1) {
        const unsigned char *state;
        unsigned page;
        UyaQuadword focus, point;

        state = *(unsigned char *const *)(camera + 112);
        /* The VU load uses the low half of the focus address as its displacement. */
        __asm__ ("lui %0,%%hi(%1)" : "=r"(page) : "i"(D_0025BA20));
        __asm__ ("lqc2 %0,%%lo(%1)(%2)"
                 : "=j"(focus) : "i"(D_0025BA20), "r"(page), "m"(D_0025BA20));
        point = loadVector(candidate);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(focus) : "j"(point));
        storeVector(delta, focus);

        if (vecDot3_Metropolis(delta, (const float *)(state + 384)) < 0.0f)
            return 1;
    }
    return 0;
}
