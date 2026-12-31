// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_effect_quad.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void lavaGunInitEffectTexState_Metropolis(char *quad);
extern unsigned long vaGetEffectTex_Metropolis(int texture);
extern float vaFastArcTan_Metropolis(float x, float y);
extern float vecLength3_Metropolis(const float *vec);
extern void matrixFromEuler4x4_Metropolis(void *matrix, const float *angles);

void lavaGunDrawGroundFlameBillboardPass_Metropolis(void *owner, const float *pos, const float *direction, unsigned int color, float size)
{
    Quad quad __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));

    lavaGunInitEffectTexState_Metropolis((char *)&quad);
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;
    quad.texture = vaGetEffectTex_Metropolis(11);
    quad.state = 0xff9000000260UL;
    quad.blend = 0x8000000048UL;
    quad.flags = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;

    angles[3] = 0;
    angles[2] = vaFastArcTan_Metropolis(direction[0], direction[1]);
    angles[1] = -vaFastArcTan_Metropolis(vecLength3_Metropolis(direction), direction[2]);
    angles[0] = 0;
    matrixFromEuler4x4_Metropolis(matrix, angles);
    matrix[3][0] = pos[0];
    matrix[3][1] = pos[1];
    matrix[3][2] = pos[2];
    matrix[3][3] = 1;

    vecScale_Metropolis(quad.pos[0], quad.pos[0], size);
    vecScale_Metropolis(quad.pos[1], quad.pos[1], size);
    vecScale_Metropolis(quad.pos[2], quad.pos[2], size);
    vecScale_Metropolis(quad.pos[3], quad.pos[3], size);
    vaFastDrawQuadReal_Metropolis(&quad, matrix, 0);
}
