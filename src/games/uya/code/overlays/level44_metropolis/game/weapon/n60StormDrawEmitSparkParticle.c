// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern float randomFloatRange_Metropolis(float low, float high);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int texture, int mode, unsigned long alpha);

void n60StormDrawEmitSparkParticle_Metropolis(unsigned char *moby)
{
    float matrix[4][4] __attribute__((aligned(16)));
    Quad q __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(moby + 104);
    unsigned char *player = *(unsigned char **)(state + 88);
    float width = randomFloatRange_Metropolis(0.75f, 0.95f);
    float length = randomFloatRange_Metropolis(2.0f, 2.5f);
    int i;

    *(UyaQuadword *)matrix[0] = *(UyaQuadword *)(moby + 208);
    storeLoadedDifferenceXYZ(matrix[1], (float *)(player + 9120), (float *)(moby + 16));
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
    vecNormalizeToLength_Metropolis(matrix[2], matrix[2], width);
    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], length);
    matrix[0][3] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][3] = 0.0f;

    vaSetupEffectTex_Metropolis((unsigned char *)&q, 63, 1, 128);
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

    *(UyaQuadword *)offset = 0;
    offset[1] = -2.0f;
    vecTransformByMatrix3_Metropolis(matrix[3], offset, moby + 192);
    {
        /* Translate xyz in place, retaining the original w lane. */
        register UyaQuadword base __asm__("vf2") = *(short *)(state + 100)
            ? loadVector((float *)state) : loadVector((float *)(state + 16));
        register UyaQuadword origin __asm__("vf1");
        __asm__ volatile ("lqc2 %0,%1\n\t"
                 "vadd.xyz %0,%0,%2\n\t"
                 "sqc2 %0,%1"
                 : "=&j"(origin), "+m"(*(UyaQuadword *)matrix[3]) : "j"(base));
    }
    matrix[3][3] = 1.0f;
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
}
