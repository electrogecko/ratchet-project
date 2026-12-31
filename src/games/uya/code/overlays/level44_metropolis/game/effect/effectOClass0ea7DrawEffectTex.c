// shelf-compile-profile: g8_opt_stack_vu0_fourquads_ps2eeas

#include "metropolis_vector.h"

typedef struct EffectQuad {
    float pos[4][4];
    int color[4];
    float uv[4][2];
    unsigned long flags;
    unsigned long texture;
    unsigned long state;
    unsigned long blend;
} Quad;

extern void vaFastDrawQuadReal_Metropolis(Quad *quad, const void *matrix, int mode);

static inline UyaQuadword loadStripVector(const float *src)
{
    UyaQuadword value;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src));
    return value;
}

static inline void stripDifferenceXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadStripVector(vector);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(loadStripVector(offset)));
    storeVector(out, result);
}

static inline void stripSumXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadStripVector(vector);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadStripVector(offset)));
    storeVector(out, result);
}

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x40
    /* 0x00 */ Vector dir;
    /* 0x10 */ char pad[24];
    /* 0x28 */ float scroll;
    /* 0x2c */ char pad2[8];
    /* 0x34 */ unsigned char hit;
    /* 0x35 */ char pad3[3];
    /* 0x38 */ float distance;
} Shot;

typedef struct { // 0x70
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ char pad2[72];
    /* 0x68 */ Shot *shot;
} Moby;

extern Vector D_00249FC0;
extern void effectOClass0ea7InitEffectTexState_Metropolis(Quad *);
extern void vaSetupEffectTex_Metropolis(Quad *, int, int, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern float randomAngleRadians_Metropolis(void);
extern void vaDrawBillboardQuad_Metropolis(float *, int, int, int, float, float, float);

void effectOClass0ea7DrawEffectTex_Metropolis(void *unused, int start, int end, Moby *m)
{
    Quad q __attribute__((aligned(16)));
    Vector base;
    Vector view;
    Vector step;
    Vector tip;
    Vector side;
    Vector camera;
    Vector pos;
    Shot *shot = m->shot;
    int i;

    effectOClass0ea7InitEffectTexState_Metropolis(&q);
    vaSetupEffectTex_Metropolis(&q, 47, 0, 128);
    q.color[0] = q.color[1] = -1;
    q.color[2] = q.color[3] = 0x40ffffff;
    q.uv[0][0] = 0.f;
    q.uv[0][1] = 0.f;
    q.uv[1][0] = 0.f;
    q.uv[1][1] = 1.f;
    q.uv[2][0] = 1.f;
    q.uv[2][1] = 0.f;
    q.uv[3][0] = 1.f;
    q.uv[3][1] = 1.f;

    /* Preserve the retail UV wrap comparison, including equality. */
    for (i = 0; i < 4; i++) {
        q.uv[i][0] -= shot->scroll;
        if (q.uv[i][0] <= 7.f)
            q.uv[i][0] += 7.f;
    }
    shot->scroll += .1f;
    if (shot->scroll >= 4.f)
        shot->scroll -= 4.f;
    vecNormalizeToLength_Metropolis(base, shot->dir, -.17f);
    stripSumXYZ(base, m->pos, base);
    storeVector(camera, loadStripVector(D_00249FC0));
    stripDifferenceXYZ(view, m->pos, camera);
    if (shot->hit && shot->distance < 4.f)
        vecNormalizeToLength_Metropolis(step, shot->dir, -shot->distance);
    else
        vecNormalizeToLength_Metropolis(step, shot->dir, -4.f);
    stripSumXYZ(tip, base, step);
    vecCross_Metropolis(side, view, step);
    vecNormalizeToLength_Metropolis(side, side, .1f);
    stripSumXYZ(q.pos[0], m->pos, side);
    stripDifferenceXYZ(q.pos[1], m->pos, side);
    
    stripSumXYZ(q.pos[2], tip, side);
    stripDifferenceXYZ(q.pos[3], tip, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    /* Extend the last edge and fade the second strip. */
    q.color[0] = q.color[2];
    q.color[1] = q.color[3];
    q.color[2] = q.color[3] = 0x801010;
    *(UyaQuadword *)q.pos[0] = *(UyaQuadword *)q.pos[2];
    *(UyaQuadword *)q.pos[1] = *(UyaQuadword *)q.pos[3];
    stripSumXYZ(q.pos[2], q.pos[2], step);
    stripSumXYZ(q.pos[3], q.pos[3], step);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    vaSetupEffectTex_Metropolis(&q, 41, 1, 128);
    q.color[0] = q.color[1] = start;
    q.color[2] = q.color[3] = end;
    q.uv[0][0] = 0.f;
    q.uv[0][1] = 0.f;
    q.uv[1][0] = 0.f;
    q.uv[1][1] = 1.f;
    q.uv[2][0] = 1.f;
    q.uv[2][1] = 0.f;
    q.uv[3][0] = 1.f;
    q.uv[3][1] = 1.f;
    vecNormalizeToLength_Metropolis(side, side, .2f);
    stripSumXYZ(q.pos[0], m->pos, side);
    stripDifferenceXYZ(q.pos[1], m->pos, side);
    storeVector(pos, loadStripVector(m->pos));
    stripSumXYZ(tip, pos, step);
    stripSumXYZ(tip, tip, step);
    stripSumXYZ(q.pos[2], tip, side);
    stripDifferenceXYZ(q.pos[3], tip, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
    q.color[0] = q.color[1] = start;
    q.color[2] = q.color[3] = end;
    vecNormalizeToLength_Metropolis(side, side, .4f);
    vecNormalizeToLength_Metropolis(base, shot->dir, -.1f);
    stripSumXYZ(base, m->pos, base);
    stripSumXYZ(q.pos[0], base, side);
    stripDifferenceXYZ(q.pos[1], base, side);
    stripSumXYZ(tip, base, step);
    stripSumXYZ(tip, tip, step);
    stripSumXYZ(q.pos[2], tip, side);
    stripDifferenceXYZ(q.pos[3], tip, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
    vaDrawBillboardQuad_Metropolis(m->pos, 19, 0x60804020, 1, .3f, .08f, randomAngleRadians_Metropolis());
}
