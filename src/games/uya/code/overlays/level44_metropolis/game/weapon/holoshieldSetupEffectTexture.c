// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int id, int mode, unsigned long alpha);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);
extern void matrixFromEuler3x3_Metropolis(void *out, const float *angles);
extern float D_002433F0[4][4];

void holoshieldSetupEffectTexture_Metropolis(const unsigned char *moby, const float *pos, int texture, unsigned int color, int mode,
        float size, float distance, float angle)
{
    Quad quad __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float rotation[3][4] __attribute__((aligned(16)));
    int i;

    vaSetupEffectTex_Metropolis((unsigned char *)&quad, texture, mode, 128);
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;

    *(UyaQuadword *)matrix[3] = *(const UyaQuadword *)pos;
    *(UyaQuadword *)matrix[0] = *(const UyaQuadword *)(moby + 192);
    *(UyaQuadword *)matrix[1] = *(const UyaQuadword *)(moby + 208);
    *(UyaQuadword *)matrix[2] = *(const UyaQuadword *)(moby + 224);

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
