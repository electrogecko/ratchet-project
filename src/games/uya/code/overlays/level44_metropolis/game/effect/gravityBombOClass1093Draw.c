// shelf-compile-profile: g8_opt_stack_vu0_beamquads_ps2eeas

#include "metropolis_quadword.h"

/* The strip reuses position storage between passes. Keep the reads distinct
 * and flush aliased quadword writes at each VU store. */
static inline void storeVector(float *out, UyaQuadword value)
{
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(value) : "memory");
}

static inline void storeSumXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)vector;
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    storeVector(out, result);
}

static inline void storeDifferenceXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = *(const UyaQuadword *)vector;
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(*(const UyaQuadword *)offset));
    storeVector(out, result);
}

/* Use explicit VU0 reads when the scheduler must see each aligned
 * load separately from the arithmetic. */
static inline UyaQuadword loadVector(const float *src)
{
    UyaQuadword value;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src));
    return value;
}

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x90
    /* 0x000 */ Vector pos[4];
    /* 0x040 */ unsigned color[4];
    /* 0x050 */ float uv[4][2];
    /* 0x070 */ char tail[32];
} Quad;

typedef struct { // 0x23b0
    /* 0x000 */ char gap[9120];
    /* 0x23a0 */ Vector pos;
} Camera;

typedef struct { // 0x60
    /* 0x000 */ char gap[24];
    /* 0x018 */ Camera *camera;
    /* 0x01c */ char pad[20];
    /* 0x030 */ float offset;
    /* 0x034 */ int unused;
    /* 0x038 */ int ticks;
    /* 0x03c */ float scale;
    /* 0x040 */ char more[16];
    /* 0x050 */ Vector end;
} Effect;

typedef struct { // 0x70
    /* 0x000 */ char gap[16];
    /* 0x010 */ Vector pos;
    /* 0x020 */ unsigned char state;
    /* 0x021 */ char pad[71];
    /* 0x068 */ Effect *effect;
} Moby;

extern void vaSetupEffectTex_Metropolis(Quad *, int, int, int);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vaFastDrawQuadReal_Metropolis(Quad *, int, int);

static inline void uv(Quad *q)
{
    q->uv[0][0] = 0.f;
    q->uv[0][1] = 0.f;
    q->uv[1][0] = 0.f;
    q->uv[1][1] = 1.f;
    q->uv[2][0] = 1.f;
    q->uv[2][1] = 0.f;
    q->uv[3][0] = 1.f;
    q->uv[3][1] = 1.f;
}

static inline void startEdge(Quad *q, Moby *m, float *side)
{
    UyaQuadword v = *(UyaQuadword *)m->pos;
    UyaQuadword y = *(UyaQuadword *)side;
    UyaQuadword z;
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(y));
    z = loadVector(m->pos);
    storeVector(q->pos[0], v);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(z) : "j"(*(UyaQuadword *)side));
    storeVector(q->pos[1], z);
}

void gravityBombOClass1093Draw_Metropolis(Moby *m)
{
    Quad q;
    Vector view, half, mid, side, start, base, eye;
    Effect *p;
    float fade;
    int i;

    if (!m || m->state == 254 || m->state == 253)
        return;
    p = m->effect;
    if (!p)
        return;

    fade = p->ticks * p->scale;
    vaSetupEffectTex_Metropolis(&q, 23, 0, 128);
    q.color[0] = q.color[1] = ((unsigned)(int)(fade * 64.f) << 24) | 0x108080;
    q.color[2] = q.color[3] = ((unsigned)(int)(fade * 64.f) << 24) | 0x101080;
    uv(&q);
    for (i = 0; i < 4; i++) {
        q.uv[i][0] -= p->offset;
        if (q.uv[i][0] <= 7.f)
            q.uv[i][0] += 7.f;
    }
    p->offset += .1f;
    if (p->offset >= 4.f)
        p->offset -= 4.f;

    {
        UyaQuadword origin = loadVector(m->pos);
        storeVector(eye, loadVector(p->camera->pos));
        storeVector(start, *(UyaQuadword *)m->pos);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(origin) : "j"(*(UyaQuadword *)eye));
        storeVector(view, origin);
    }
    storeDifferenceXYZ(half, p->end, start);
    vecScale_Metropolis(half, half, .5f);
    storeSumXYZ(mid, m->pos, half);
    vecCross_Metropolis(side, view, half);
    vecNormalizeToLength_Metropolis(side, side, .1f);

    startEdge(&q, m, side);
    storeSumXYZ(q.pos[2], mid, side);
    storeDifferenceXYZ(q.pos[3], mid, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    /* Continue from the far edge of the first strip. */
    q.color[0] = q.color[2];
    q.color[1] = q.color[3];
    q.color[2] = q.color[3] = 0x108080;
    *(UyaQuadword *)q.pos[0] = *(UyaQuadword *)q.pos[2];
    *(UyaQuadword *)q.pos[1] = *(UyaQuadword *)q.pos[3];
    __asm__ ("" : "+m"(q));
    storeSumXYZ(q.pos[2], q.pos[2], half);
    storeSumXYZ(q.pos[3], q.pos[3], half);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    /* The wide pass spans both halves and uses fresh UVs. */
    vaSetupEffectTex_Metropolis(&q, 14, 1, 128);
    q.color[0] = q.color[1] = ((unsigned)(int)(fade * 64.f) << 24) | 0x40ff;
    q.color[2] = q.color[3] = 0x40ff;
    uv(&q);
    vecNormalizeToLength_Metropolis(side, side, .6f);

    startEdge(&q, m, side);
    storeVector(base, loadVector(m->pos));

    {
        UyaQuadword v = *(UyaQuadword *)half;
        __asm__ ("vadd.xyz %0,%1,%0" : "+j"(v) : "j"(*(UyaQuadword *)base));
        storeVector(mid, v);
    }
    storeSumXYZ(mid, mid, half);
    storeSumXYZ(q.pos[2], mid, side);
    storeDifferenceXYZ(q.pos[3], mid, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
}
