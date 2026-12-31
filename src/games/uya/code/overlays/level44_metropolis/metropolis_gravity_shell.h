#ifndef UYA_METROPOLIS_GRAVITY_SHELL_H
#define UYA_METROPOLIS_GRAVITY_SHELL_H

#include "metropolis_vector.h"
#include "metropolis_effect_quad.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern unsigned long vaGetEffectTex_Metropolis(int id);
extern void effectMotionGetMovementAxisVector_Metropolis(const float *pos, float *out, int mode);
extern int D_001DB138, D_001DB13C, D_001DB140, D_001DB144, D_001DB148;
extern int D_001DB14C, D_001DB150;
extern float D_001DB154;
extern short D_00397AB0[64][4][2];
extern float D_003975B0[80][4];
extern float D_00397EB0[85][2];

/* The position and UV indices differ at the texture seam. Keep the
 * loop in the caller so ProDG retains the basis pointer across quads. */
#define DRAW_SHELL(quad, moby, matrix, basis, offset) { \
    int i, j; \
    for (i = 0; i < 64; i++) { \
        for (j = 0; j < 4; j++) { \
            float *pos = quad.pos[j]; \
            int tex = D_00397AB0[i][j][1]; \
            vecScale_Metropolis(pos, D_003975B0[D_00397AB0[i][j][0]], D_001DB154); \
            quad.uv[j][0] = D_00397EB0[tex][0]; \
            quad.uv[j][1] = D_00397EB0[tex][1]; \
            vecTransformByMatrix3_Metropolis(pos, pos, basis); \
            vecTransformByMatrix3_Metropolis(pos, pos, matrix); \
            storeSumXYZ(pos, pos, (float *)(moby + 16)); \
            storeSumXYZ(pos, pos, offset); \
        } \
        vaFastDrawQuadReal_Metropolis(&quad, 0, 0); \
    } \
}

#endif
