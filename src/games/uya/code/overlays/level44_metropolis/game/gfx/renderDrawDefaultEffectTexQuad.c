// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int id, int mode, unsigned long alpha);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern float vaFastArcTan_Metropolis(float x, float y);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float randomAngleRadians_Metropolis(void);
extern void matrixFromEuler4x4_Metropolis(void *matrix, const float *angles);
extern float randomFloatRange_Metropolis(float low, float high);
extern float D_00249E80[];

void renderDrawDefaultEffectTexQuad_Metropolis(const float *position, int color, int large)
{
    Quad q __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float size;
    unsigned tint;
    float *view;

    q.pos[0][2] = -2.0f;
    q.pos[1][2] = 2.0f;
    q.pos[2][2] = -2.0f;
    q.pos[3][2] = 2.0f;
    q.pos[0][0] = 0.0f;
    q.pos[1][0] = 0.0f;
    q.pos[2][0] = 0.0f;
    q.pos[3][0] = 0.0f;
    q.pos[0][1] = -2.0f;
    q.pos[1][1] = -2.0f;
    q.pos[2][1] = 2.0f;
    q.pos[3][1] = 2.0f;
    q.pos[0][3] = 1.0f;
    q.pos[1][3] = 1.0f;
    q.pos[2][3] = 1.0f;
    q.pos[3][3] = 1.0f;
    vaSetupEffectTex_Metropolis((unsigned char *)&q, 44, 1, 128);

    /* Preserve the original signed shifts and channel masks. */
    tint = ((unsigned)randomIntRangeInclusive_Metropolis(48, 64) << 24) |
        ((unsigned)(color >> 17) << 16) | ((color >> 9) & 0xff00) | ((color >> 1) & 0xff);
    q.color[0] = q.color[1] = q.color[2] = q.color[3] = tint;
    q.uv[0][0] = 0.0f;
    q.uv[0][1] = 0.0f;
    q.uv[1][0] = 0.0f;
    q.uv[1][1] = 1.0f;
    q.uv[2][0] = 1.0f;
    q.uv[2][1] = 0.0f;
    q.uv[3][0] = 1.0f;
    q.uv[3][1] = 1.0f;

    /* Face the view, apply random roll and bias the origin toward the eye. */
    view = D_00249E80;
    angles[3] = 0.0f;
    angles[2] = vaFastArcTan_Metropolis(view[80] - position[0], view[81] - position[1]);
    angles[1] = -vaFastArcTan_Metropolis(vecDistance3_Metropolis(position, view + 80), view[82] - position[2]);
    angles[0] = randomAngleRadians_Metropolis();
    matrixFromEuler4x4_Metropolis(matrix, angles);
    storeLoadedDifferenceXYZ(offset, view + 80, position);
    vecNormalizeToLength_Metropolis(offset, offset, 0.25f);
    matrix[3][0] = position[0] + offset[0];
    matrix[3][1] = position[1] + offset[1];
    matrix[3][2] = position[2] + offset[2];
    matrix[3][3] = 1.0f;

    /* Draw three layers, halving the preceding footprint for each inner pass. */
    size = randomFloatRange_Metropolis(0.3f, 0.4f);
    if (large)
        size += size;

    vecScale_Metropolis(q.pos[0], q.pos[0], size);
    vecScale_Metropolis(q.pos[1], q.pos[1], size);
    vecScale_Metropolis(q.pos[2], q.pos[2], size);
    vecScale_Metropolis(q.pos[3], q.pos[3], size);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);

    vecScale_Metropolis(q.pos[0], q.pos[0], 0.5f);
    vecScale_Metropolis(q.pos[1], q.pos[1], 0.5f);
    vecScale_Metropolis(q.pos[2], q.pos[2], 0.5f);
    vecScale_Metropolis(q.pos[3], q.pos[3], 0.5f);
    q.color[0] = q.color[1] = q.color[2] = q.color[3] =
        color + ((unsigned)randomIntRangeInclusive_Metropolis(64, 127) << 24);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);

    vecScale_Metropolis(q.pos[0], q.pos[0], 0.5f);
    vecScale_Metropolis(q.pos[1], q.pos[1], 0.5f);
    vecScale_Metropolis(q.pos[2], q.pos[2], 0.5f);
    vecScale_Metropolis(q.pos[3], q.pos[3], 0.5f);
    q.color[0] = q.color[1] = q.color[2] = q.color[3] =
        0x7f7f7f + ((unsigned)randomIntRangeInclusive_Metropolis(64, 127) << 24);
    vaFastDrawQuadReal_Metropolis(&q, matrix, 0);
}
