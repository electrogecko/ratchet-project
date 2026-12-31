// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_effect_quad.h"

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void lavaGunInitEffectTexState_Metropolis(char *quad);
extern unsigned long vaGetEffectTex_Metropolis(int texture);
extern float vaFastArcTan_Metropolis(float x, float y);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float randomAngleRadians_Metropolis(void);
extern void matrixFromEuler4x4_Metropolis(void *matrix, const float *angles);

typedef struct {
    unsigned char reserved[9120];
    float point[4];
} Target;

void lavaGunDrawMuzzleGlowPass_Metropolis(unsigned char *owner, const float *pos, unsigned int color, float size)
{
    Quad quad __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(owner + 104);
    Target *target = *(Target **)(state + 44);

    lavaGunInitEffectTexState_Metropolis((char *)&quad);
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;
    quad.texture = vaGetEffectTex_Metropolis(44);
    quad.state = 0xff9000000260UL;
    quad.blend = 0x8000000048UL;
    quad.flags = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;

    angles[3] = 0;
    angles[2] = vaFastArcTan_Metropolis(target->point[0] - pos[0], target->point[1] - pos[1]);
    angles[1] = -vaFastArcTan_Metropolis(vecDistance3_Metropolis(pos, target->point), target->point[2] - pos[2]);
    angles[0] = randomAngleRadians_Metropolis();
    matrixFromEuler4x4_Metropolis(matrix, angles);
    storeLoadedDifferenceXYZ(delta, target->point, pos);
    vecNormalizeToLength_Metropolis(delta, delta, 0.25f);
    matrix[3][0] = pos[0] + delta[0];
    matrix[3][1] = pos[1] + delta[1];
    matrix[3][2] = pos[2] + delta[2];
    matrix[3][3] = 1;

    vecScale_Metropolis(quad.pos[0], quad.pos[0], size);
    vecScale_Metropolis(quad.pos[1], quad.pos[1], size);
    vecScale_Metropolis(quad.pos[2], quad.pos[2], size);
    vecScale_Metropolis(quad.pos[3], quad.pos[3], size);
    vaFastDrawQuadReal_Metropolis(&quad, matrix, 0);
}
