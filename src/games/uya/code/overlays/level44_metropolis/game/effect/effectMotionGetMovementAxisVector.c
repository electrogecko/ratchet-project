// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_quadword.h"

extern int D_00242B3C;
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void effectMotionGetMovementAxisVector_Metropolis(void *unused, float *axis, int positive)
{
    if (!D_00242B3C) {
        /* Rotate vf0 (0, 0, 0, 1) to the positive Z axis. */
        UyaQuadword up;
        __asm__ ("vmr32.xyzw %0,vf0" : "=j"(up));
        *(UyaQuadword *)axis = up;
    }
    if (!positive)
        vecScale_Metropolis(axis, axis, -1.0f);
}
