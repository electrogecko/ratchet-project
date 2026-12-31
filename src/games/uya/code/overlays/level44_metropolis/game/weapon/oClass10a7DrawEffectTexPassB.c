// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g0

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern unsigned long vaGetEffectTex_Metropolis(int id);
extern float D_00246A80[4][4];
extern float D_0037DC40[][48];

void oClass10a7DrawEffectTexPassB_Metropolis(unsigned char *moby)
{
    Quad q __attribute__((aligned(16)));
    float mat[4][4] __attribute__((aligned(16)));
    float vertex[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    unsigned char *player = *(unsigned char **)(*(unsigned char **)(moby + 104) + 84);
    int index = 0;
    int i;

    if (player)
        index = *(int *)(player + 9540);

    q.texture = vaGetEffectTex_Metropolis(11);
    q.blend = 0x8000000048UL;
    q.state = 0xff9000000260UL;
    q.color[0] = q.color[1] = q.color[2] = q.color[3] = 0x7f207f7f;
    q.flags = 0;
    q.uv[0][0] = 0.0f;
    q.uv[0][1] = 0.0f;
    q.uv[1][0] = 0.0f;
    q.uv[1][1] = 1.0f;
    q.uv[2][0] = 1.0f;
    q.uv[2][1] = 0.0f;
    q.uv[3][0] = 1.0f;
    q.uv[3][1] = 1.0f;

    vecNormalizeToLength_Metropolis(dir, (float *)(moby + 208), -0.5f);
    storeLoadedSumXYZ(mat[3], D_0037DC40[index], dir);
    /* Retail only guards the view index. The basis still requires a player. */
    storeLoadedDifferenceXYZ(dir, (float *)(player + 9120), mat[3]);
    vecNormalizeToLength_Metropolis(mat[0], dir, 1.0f);
    vecCross_Metropolis(mat[1], mat[0], (float *)(player + 592));
    vecNormalizeToLength_Metropolis(mat[1], mat[1], -1.0f);
    vecCross_Metropolis(mat[2], mat[1], mat[0]);

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(vertex, D_00246A80[i], 0.4f);
        vecTransformByMatrix4_Metropolis(q.pos[i], vertex, mat);
    }
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    /* Signed white uses a single sign-extended immediate. */
    ((int *)q.color)[0] = ((int *)q.color)[1] = ((int *)q.color)[2] = ((int *)q.color)[3] = -1;

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(vertex, D_00246A80[i], 0.1f);
        vecTransformByMatrix4_Metropolis(q.pos[i], vertex, mat);
    }
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
}
