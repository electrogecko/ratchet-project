// shelf-compile-profile: g8_opt_stack_vu0_fpu2_teambeam_ps2eeas

#include "metropolis_quadword.h"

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

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x90
    /* 0x00 */ Vector pos[4];
    /* 0x40 */ unsigned color[4];
    /* 0x50 */ float uv[4][2];
    /* 0x70 */ char tail[32];
} Quad;

typedef struct { // 0x2c
    /* 0x00 */ char pad[24];
    /* 0x18 */ float phase;
    /* 0x1c */ int id;
    /* 0x20 */ char gap[8];
    /* 0x28 */ int active;
} Effect;

typedef struct { // 0x70
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ char gap[72];
    /* 0x68 */ Effect *p;
} Moby;

typedef struct { // 0x460
    /* 0x00 */ Vector pos;
    /* 0x10 */ char gap[1104];
} Camera;

extern int *D_0034F4EC;
extern u8 D_00246448[], D_00246449[], D_0024644A[];
extern Camera D_0024A040[];
extern int D_00241298;
extern void vaSetupEffectTex_Metropolis(Quad *, int, int, int);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vaFastDrawQuadReal_Metropolis(Quad *, int, int);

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

void oClass0cbeDrawPrepCallback_Metropolis(Moby *m)
{
    Quad q;
    Vector top, view, axis, side, base;
    Effect *p = m->p;
    int *slot = D_0034F4EC + p->id;
    int *other = slot, team, percent;
    int i, bright;
    u8 red, green, blue;

    /* Team and percentage use separate copies of the same slot pointer. */
    __asm__ ("" : "+&r"(other) : "r"(slot));
    team = slot[34];
    percent = other[58];
    if (team == -1) {
        blue = green = red = 255;
    } else {
        float white;
        if (percent > 80)
            p->active = 1;
        white = (100.f - percent) * 255.f / 100.f;
        red = D_00246448[team * 3] * (float)percent / 100.f + white;
        green = D_00246449[team * 3] * (float)percent / 100.f + white;
        blue = D_0024644A[team * 3] * (float)percent / 100.f + white;
    }

    vaSetupEffectTex_Metropolis(&q, 23, 0, 128);
    q.color[0] = q.color[1] = ((green << 8) | 0x40000000) | (blue << 16) | red;
    q.color[3] = q.color[2] = (green << 8) | (blue << 16) | red;
    q.uv[0][0] = 0.f;
    q.uv[0][1] = 0.f;
    q.uv[1][0] = 0.f;
    q.uv[1][1] = 1.f;
    q.uv[2][0] = 5.f;
    q.uv[2][1] = 0.f;
    q.uv[3][0] = 5.f;
    q.uv[3][1] = 1.f;

    for (i = 0; i < 4; i++) {
        q.uv[i][0] -= p->phase;
        if (q.uv[i][0] <= 7.f)
            q.uv[i][0] += 7.f;
    }
    p->phase += .1f;
    if (p->phase >= 4.f)
        p->phase -= 4.f;

    /* Face the beam toward the camera and anchor its upper edge at Z = 500. */
    *(UyaQuadword *)top = *(UyaQuadword *)m->pos;
    top[2] = 500.f;
    storeVector(base, loadVector(m->pos));
    storeDifferenceXYZ(view, m->pos, D_0024A040[D_00241298].pos);
    storeDifferenceXYZ(axis, top, base);
    vecCross_Metropolis(side, view, axis);
    vecNormalizeToLength_Metropolis(side, side, 2.f);
    startEdge(&q, m, side);
    storeSumXYZ(q.pos[2], top, side);
    storeDifferenceXYZ(q.pos[3], top, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    vaSetupEffectTex_Metropolis(&q, 14, 1, 128);
    /* Widen the second pass and saturate its red channel. */
    bright = red + 32;
    if (bright > 255) bright = 255;
    q.color[0] = q.color[1] = ((green << 8) | 0x40000000) | (blue << 16) | bright;
    q.color[3] = q.color[2] = (green << 8) | (blue << 16) | bright;
    q.uv[0][0] = 0.f;
    q.uv[0][1] = 0.f;
    q.uv[1][0] = 0.f;
    q.uv[1][1] = 1.f;
    q.uv[2][0] = 1.f;
    q.uv[2][1] = 0.f;
    q.uv[3][0] = 1.f;
    q.uv[3][1] = 1.f;
    vecNormalizeToLength_Metropolis(side, side, 6.f);
    startEdge(&q, m, side);
    storeSumXYZ(q.pos[2], top, side);
    storeDifferenceXYZ(q.pos[3], top, side);
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);
}
