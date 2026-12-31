// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB138 D_001DB13C D_001DB140 D_001DB144 D_001DB148 D_001DB14C D_001DB150 D_001DB154

#include "metropolis_gravity_shell.h"

void gravityBombOClass1091DrawPassA_Metropolis(unsigned char *moby)
{
    Quad quad __attribute__((aligned(16)));
    float basis[3][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(moby + 104);
    const void *matrix = moby + 192;

    quad.texture = vaGetEffectTex_Metropolis(D_001DB14C);
    quad.blend = (unsigned long)D_001DB138 | ((unsigned long)D_001DB13C << 2) |
        ((unsigned long)D_001DB140 << 4) | ((unsigned long)D_001DB144 << 6) |
        ((unsigned long)D_001DB148 << 32);
    quad.state = 0xff9000000260UL;
    quad.flags = 0;

    clearQuadword(basis[0]);
    clearQuadword(basis[1]);
    clearQuadword(basis[2]);
    basis[0][0] = *(float *)(state + 16) * 2.0f;
    basis[1][1] = *(float *)(state + 16) * 2.0f;
    basis[2][2] = *(float *)(state + 16) * 0.25f;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] =
        D_001DB150 + (*(unsigned int *)(state + 36) << 24);

    effectMotionGetMovementAxisVector_Metropolis((float *)(moby + 16), offset, 1);
    vecScale_Metropolis(offset, offset, 0.25f);
    DRAW_SHELL(quad, moby, matrix, basis, offset);
}
