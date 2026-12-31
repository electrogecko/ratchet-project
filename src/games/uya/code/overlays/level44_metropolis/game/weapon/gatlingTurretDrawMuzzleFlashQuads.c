// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC0C4

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern float randomFloatRange_Metropolis(float low, float high);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int texture, int mode, unsigned long alpha);
extern void mobyBuildJointWorldMatrix_Metropolis(void *moby, int joint, void *out);
extern float D_001DC0C4;
extern float D_00249FC0[4];

void gatlingTurretDrawMuzzleFlashQuads_Metropolis(void *moby)
{
    float matrix[4][4] __attribute__((aligned(16)));
    float joint[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    Quad q __attribute__((aligned(16)));
    float width = randomFloatRange_Metropolis(0.75f, 0.95f);
    float length = randomFloatRange_Metropolis(2.0f, 2.5f);
    int i;

    mobyBuildJointWorldMatrix_Metropolis(moby, 3, joint);
    vecNormalizeToLength_Metropolis(offset, joint[1], D_001DC0C4);
    {
        register UyaQuadword delta __asm__("vf2") = loadVector(offset);
        register UyaQuadword pos __asm__("vf1") = loadVector(joint[3]);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(delta));
        *(UyaQuadword *)joint[3] = pos;
    }
    vecNormalizeToLength_Metropolis(matrix[0], joint[1], -1.0f);
    {
        unsigned high;
        register UyaQuadword eye __asm__("vf1");
        register UyaQuadword center __asm__("vf2");
        /* Pair the joint load with the split camera relocation. */
        __asm__ ("lui %0,%%hi(%3)\n\t"
                 "lqc2 %1,%4\n\t"
                 "lqc2 %2,%%lo(%3)(%0)"
                 : "=&r"(high), "=j"(center), "=j"(eye)
                 : "i"(D_00249FC0), "m"(*(UyaQuadword *)joint[3]) : "memory");
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(eye) : "j"(center));
        *(UyaQuadword *)matrix[1] = eye;
    }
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

    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)joint[3];
    matrix[3][3] = 1.0f;
    /* Retail draws the same flash six times. */
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
}
