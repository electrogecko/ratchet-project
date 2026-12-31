// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001DB7C4 D_001DB7C8 D_001DB7D0

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern unsigned long vaGetEffectTex_Metropolis(int id);
extern float D_001DB7D0[4][4];
extern float D_001DB7C4, D_001DB7C8;
extern int D_00241298;
extern float D_0024A040[][280];

void oClass0cbeVuInstructionFragment_Metropolis(unsigned char *moby)
{
    Quad q __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(moby + 104);
    int i;

    *(UyaQuadword *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;

    q.texture = vaGetEffectTex_Metropolis(11);
    q.blend = 0x8000000048UL;
    q.state = 0xff9000000260UL;
    q.flags = 5;
    q.uv[0][0] = 0.0f;
    q.uv[0][1] = 0.0f;
    q.uv[1][0] = 0.0f;
    q.uv[1][1] = 1.0f;
    q.uv[2][0] = 1.0f;
    q.uv[2][1] = 0.0f;
    q.uv[3][0] = 1.0f;
    q.uv[3][1] = 1.0f;
    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)(state + 592);
    storeLoadedDifferenceXYZ(matrix[0], D_0024A040[D_00241298], matrix[3]);

    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], 1.0f);
    vecCross_Metropolis(matrix[1], matrix[0], up);
    vecNormalizeToLength_Metropolis(matrix[1], matrix[1], 1.0f);
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
    vecScale_Metropolis(offset, matrix[0], D_001DB7C4);
    {
        register UyaQuadword center __asm__("vf1") = loadVector(matrix[3]);
        register UyaQuadword delta __asm__("vf2") = loadVector(offset);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(center) : "j"(delta));
        *(UyaQuadword *)matrix[3] = center;
    }

    q.color[0] = q.color[1] = q.color[2] = q.color[3] =
        (*(unsigned int *)(moby + 120) & 0xffffff) | 0x40000000;

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(q.pos[i], D_001DB7D0[i], D_001DB7C8);
        vecTransformByMatrix4_Metropolis(q.pos[i], q.pos[i], matrix);
    }
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
}
