#ifndef UYA_METROPOLIS_EFFECT_QUAD_H
#define UYA_METROPOLIS_EFFECT_QUAD_H

typedef struct EffectQuad {
    float pos[4][4];
    unsigned int color[4];
    float uv[4][2];
    unsigned long flags, texture, state, blend;
} Quad;

extern void vaFastDrawQuadReal_Metropolis(Quad *quad, const void *matrix, int mode);

#endif
