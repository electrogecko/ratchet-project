// shelf-compile-profile: g8_opt_stack_vu0_billboard_ps2eeas_g0

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int id, int mode, unsigned long alpha);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);
extern void matrixFromEuler3x3_Metropolis(void *out, const float *angles);
extern float D_002433F0[4][4];
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *left, const float *right);
extern const float D_00249FC0[4];
extern unsigned char D_0024A190[][1120];
extern int D_00241298;

void vaDrawBillboardQuad_Metropolis(const float *pos, int texture, unsigned int color, int mode,
        float size, float distance, float angle)
{
    Quad quad __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float rotation[3][4] __attribute__((aligned(16)));
    int i;
    UyaQuadword origin;
    unsigned int high;
    register UyaQuadword eye __asm__("vf2");

    vaSetupEffectTex_Metropolis((unsigned char *)&quad, texture, mode, 128);
    quad.color[0] = color;

    /* Use a split relocation for the aligned camera reference. */
    origin = *(const UyaQuadword *)pos;
    __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00249FC0));
    __asm__ ("lqc2 %0,%%lo(%1)(%2)" : "=j"(eye) : "i"(D_00249FC0), "r"(high) : "memory");
    __asm__ ("sq %1,%0" : "=m"(*(UyaQuadword *)matrix[3]) : "r"(origin));

    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[3] = color;
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;

    {
        register UyaQuadword center __asm__("vf1") = loadParticleVector(matrix[3]);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(eye) : "j"(center));
        storeVector(matrix[0], eye);
    }
    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], 1.0f);
    {
        unsigned char *view = D_0024A190[D_00241298];
        /* Form the view base before adding the axis displacement. */
        __asm__ ("" : "+r"(view));
        vecCross_Metropolis(matrix[1], matrix[0], (float *)(view + 128));
    }
    vecNormalizeToLength_Metropolis(matrix[1], matrix[1], 1.0f);
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);

    if (angle != 0.0f) {
        *(UyaQuadword *)offset = 0;
        offset[0] = angle;
        matrixFromEuler3x3_Metropolis(rotation, offset);
        matrixMultiply3x3_Metropolis(matrix, matrix, rotation);
    }
    vecScale_Metropolis(offset, matrix[0], distance);
    addLoadedOffset(matrix[3], matrix[3], offset);

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(quad.pos[i], D_002433F0[i], size);
        vecTransformByMatrix4_Metropolis(quad.pos[i], quad.pos[i], matrix);
    }
    vaFastDrawQuadReal_Metropolis(&quad, 0, 0);
}
