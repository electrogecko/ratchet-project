// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB590
#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern float randomFloatRange_Metropolis(float low, float high);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int texture, int mode, unsigned long alpha);
extern float D_001DB590;
extern int D_00241298;
extern float D_0024A040[][280];

void n60StormShotDrawCameraFacingFlash_Metropolis(unsigned char *moby)
{
    float matrix[4][4] __attribute__((aligned(16)));
    Quad q __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float *axis = *(float **)(moby + 104);
    float width = randomFloatRange_Metropolis(0.45f, 0.7f);
    float length = randomFloatRange_Metropolis(4.0f, 4.5f);
    int i;

    vecNormalizeToLength_Metropolis(matrix[0], axis, 1.0f);
    storeLoadedDifferenceXYZ(matrix[1], D_0024A040[D_00241298], (float *)(moby + 16));
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
    vecNormalizeToLength_Metropolis(matrix[2], matrix[2], width);
    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], length);
    matrix[0][3] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][3] = 0.0f;

    vaSetupEffectTex_Metropolis((unsigned char *)&q, 63, 0, 128);
    q.uv[0][0] = 0.0f;
    q.uv[0][1] = 0.0f;
    q.uv[1][0] = 0.0f;
    q.uv[1][1] = 1.0f;
    q.uv[2][0] = 1.0f;
    q.uv[2][1] = 0.0f;
    q.uv[3][0] = 1.0f;
    q.uv[3][1] = 1.0f;

    for (i = 0; i < 4; i++) {
        float *pos;
        clearQuadword(q.pos[i]);
        pos = q.pos[i];
        pos[0] = i < 2 ? 0.0f : 1.0f;
        pos[1] = 0.0f;
        pos[2] = (i & 1) ? 1.0f : -1.0f;
        pos[3] = 1.0f;
        q.color[i] = 0x7fffffff;
    }

    vecNormalizeToLength_Metropolis(offset, axis, D_001DB590);
    addLoadedOffset(matrix[3], offset, (float *)(moby + 16));
    matrix[3][3] = 1.0f;
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
}
