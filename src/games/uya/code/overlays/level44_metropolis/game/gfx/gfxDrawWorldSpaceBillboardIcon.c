// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001D7B60

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern unsigned long vaGetEffectTex_Metropolis(int id);
extern float D_001D7B60[4][4];
extern float D_00249FC0[4];

void gfxDrawWorldSpaceBillboardIcon_Metropolis(const float *position, unsigned color, float size, float distance)
{
    Quad q __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    unsigned high;
    register UyaQuadword eye __asm__("vf2");
    int i;

    *(UyaQuadword *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;

    q.texture = vaGetEffectTex_Metropolis(11);
    q.blend = 0x8000000048UL;
    q.state = 0xff9000000260UL;
    q.flags = 5;

    /* Load the camera position via a split absolute relocation. */
    __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00249FC0));
    *(UyaQuadword *)matrix[3] = *(const UyaQuadword *)position;
    __asm__ ("lqc2 %0,%%lo(%1)(%2)" : "=j"(eye) : "i"(D_00249FC0), "r"(high));
    q.uv[0][0] = 0.0f;
    q.uv[0][1] = 0.0f;
    q.uv[1][0] = 0.0f;
    q.uv[1][1] = 1.0f;
    q.uv[2][0] = 1.0f;
    q.uv[2][1] = 0.0f;
    q.uv[3][0] = 1.0f;
    q.uv[3][1] = 1.0f;
    {
        register UyaQuadword center __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(center) : "m"(*(UyaQuadword *)matrix[3]) : "memory");
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(eye) : "j"(center));
        storeVector(matrix[0], eye);
    }

    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], 1.0f);
    vecCross_Metropolis(matrix[1], matrix[0], up);
    vecNormalizeToLength_Metropolis(matrix[1], matrix[1], 1.0f);
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
    vecScale_Metropolis(offset, matrix[0], distance);
    {
        register UyaQuadword center __asm__("vf1") = loadVector(matrix[3]);
        register UyaQuadword delta __asm__("vf2") = loadVector(offset);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(center) : "j"(delta) : "memory");
        *(UyaQuadword *)matrix[3] = center;
    }

    q.color[0] = q.color[1] = q.color[2] = q.color[3] = color;

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(q.pos[i], D_001D7B60[i], size);
        vecTransformByMatrix4_Metropolis(q.pos[i], q.pos[i], matrix);
    }
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
}
