// shelf-compile-profile: g8_quadframe_vu0_burstfields_ps2eeas
// shelf-hoist-only: D_001D5A08

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x70
    /* 0x000 */ float radius;
    /* 0x004 */ float diameter;
    /* 0x008 */ float flash;
    /* 0x00c */ float size;
    /* 0x010 */ short life;
    /* 0x012 */ short time;
    /* 0x014 */ short delay;
    /* 0x016 */ short count;
    /* 0x018 */ short visible;
    /* 0x01a */ short p26;
    /* 0x01c */ short p28;
    /* 0x01e */ short p30;
    /* 0x020 */ int a;
    /* 0x024 */ int b;
    /* 0x028 */ int c;
    /* 0x02c */ int d;
    /* 0x030 */ short opt;
    /* 0x032 */ short kind;
    /* 0x034 */ short pad;
    /* 0x036 */ short tail;
    /* 0x038 */ void *owner;
    /* 0x03c */ short mode;
    /* 0x03e */ short max;
    /* 0x040 */ unsigned color[9];
    /* 0x064 */ int flags;
    /* 0x068 */ float u;
    /* 0x06c */ float v;
} Burst;

typedef struct { // 0xf0
    /* 0x000 */ u8 pad[16];
    /* 0x010 */ Vector pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 gap[15];
    /* 0x030 */ u8 opacity;
    /* 0x031 */ u8 gap1;
    /* 0x032 */ short id;
    /* 0x034 */ u8 gap2[52];
    /* 0x068 */ Burst *burst;
    /* 0x06c */ u8 gap3[84];
    /* 0x0c0 */ Vector axis[3];
} Moby;

typedef struct { // 0x460
    /* 0x000 */ Vector pos;
    /* 0x010 */ char pad[16];
    /* 0x020 */ float shake;
    /* 0x024 */ int gap;
    /* 0x028 */ int time;
    /* 0x02c */ int reset;
    /* 0x030 */ char gap2[848];
    /* 0x380 */ Vector forward;
    /* 0x390 */ char tail[208];
} Camera;

extern Camera D_0024A040[];
/* The GP-relative index and the absolute camera index alias at runtime. */
extern int D_00241298, D_001D5A08;
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void vecCross_Metropolis(float *, float *, float *);
extern void mobyProjectLinkedTransformState_Metropolis(Moby *, void *, float *, float *);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern float vecDot3_Metropolis(float *, float *);
extern float vaFastArcSin_Metropolis(float);
extern void n60StormShotEmitVisualParticles_Metropolis(Moby *, float *, float *, float);

Moby *sharedEffectBurstCreate_Metropolis(
    float *pos, int shake, int a, int b, int c, int d, short kind, short opt,
    float size, float spread, float v, float u, short visible, short p28, short p26, short p30,
    short count, short mode, int flags, void *owner, unsigned c0, unsigned c1, unsigned c2,
    unsigned c3, unsigned c4, unsigned c5, unsigned c6, unsigned c7, unsigned c8, short tail)
{
    Vector direction;
    Vector axis;
    Vector offset;
    Vector sphere;
    Vector delta;
    Moby *m = vaMobyCreateFunc_Metropolis(5025, 128);
    Burst *p;
    float angle;

    if (!m)
        goto done;

    m->opacity = 255;
    m->id = 255;
    m->state = 0;
    p = m->burst;
    *(UyaQuadword *)m->pos = *(UyaQuadword *)pos;
    m->pos[3] = 1.f;

    /* Build the effect basis from the camera direction and movement axis. */
    storeLoadedDifferenceXYZ(direction, D_0024A040[D_00241298].pos, m->pos);
    vecNormalizeToLength_Metropolis(direction, direction, 1.f);
    effectMotionGetMovementAxisVector_Metropolis(m->pos, axis, 1);
    *(UyaQuadword *)m->axis[0] = *(UyaQuadword *)direction;
    vecCross_Metropolis(m->axis[1], m->axis[0], axis);
    vecNormalizeToLength_Metropolis(m->axis[1], m->axis[1], 1.f);
    vecCross_Metropolis(m->axis[2], m->axis[1], m->axis[0]);
    m->axis[0][3] = m->axis[1][3] = m->axis[2][3] = 0.f;

    p->a = a;
    p->b = b;
    p->c = c;
    p->d = d;
    p->kind = kind;
    p->p28 = p28;
    p->time = 60;
    p->opt = opt;
    p->p26 = p26;
    p->p30 = p30;
    p->visible = visible;
    p->count = count;
    p->max = 8;
    p->mode = mode;
    p->radius = size + size;
    p->diameter = 4.f * size;
    p->life = 60;
    p->size = size;
    p->owner = owner;

    p->color[0] = c0;
    p->color[1] = c1;
    p->color[2] = c2;
    p->color[3] = c3;
    p->color[4] = c4;
    p->color[5] = c5;
    p->color[6] = c6;
    p->color[7] = c7;
    p->v = v;
    p->u = u;
    p->color[8] = c8;
    p->flags = flags;
    p->tail = tail;

    clearQuadword(offset);
    if (owner)
        mobyProjectLinkedTransformState_Metropolis(m, owner, m->pos, offset);

    *(UyaQuadword *)sphere = *(UyaQuadword *)m->pos;
    sphere[3] = size * 3.f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(sphere, 0, 128.f) == 1) {
        p->delay = 10;
        p->flash = .1f;
        if (shake && vecDistanceSquared_Metropolis(pos, D_0024A040[D_00241298].pos) < 2304.f) {
            D_0024A040[0].time = 40;
            D_0024A040[0].shake = .075f;
            D_0024A040[0].reset = 0;
        }

        if (p->visible) {
            storeLoadedDifferenceXYZ(delta, m->pos, D_0024A040[D_001D5A08].pos);
            vecNormalizeToLength_Metropolis(delta, delta, 1.f);
            angle = 1.57079637f - vaFastArcSin_Metropolis(
                vecDot3_Metropolis(delta, D_0024A040[D_00241298].forward));
            p->visible = 0;
            if (angle < .4537856f)
                p->visible = 1;
        }
    } else {
        p->delay = 0;
        p->visible = 0;
    }

    n60StormShotEmitVisualParticles_Metropolis(m, axis, offset, spread);

done:
    return m;
}
