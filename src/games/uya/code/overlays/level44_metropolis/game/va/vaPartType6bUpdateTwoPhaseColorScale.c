// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;
typedef struct {
    float dir[3];
    int color;
    u8 spin, lifetime, alpha, flags;
    u8 limit, start, end, distance;
    float small, large;
} Data;
typedef struct {
    int pad, color;
    u8 angle, pad1;
    short time;
    float scale;
    Vector pos;
    Data data;
} Particle;
extern void vecCopy4_Metropolis(float *, float *);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern float easeSquare_Metropolis(float);
extern void vecScale_Metropolis(float *, float *, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(Particle *);

void vaPartType6bUpdateTwoPhaseColorScale_Metropolis(Particle *p)
{
    Data *d = &p->data;
    Vector dir, step;
    float t, limit, start, speed, distance;

    /* Preserve the EE register order for the packed 1/128 increments. */
    register float unit __asm__("$f0") = 1.0f / 128.0f;
    register float rawStart __asm__("$f3");
    register float rawEnd __asm__("$f4");
    register float rawLimit __asm__("$f5");
    float rawDistance;
    register int endByte __asm__("$6");

    dir[1] = d->dir[1];
    rawStart = d->start;
    rawLimit = d->limit;
    rawDistance = d->distance;
    endByte = d->end;
    rawEnd = endByte;
    start = rawStart * unit;
    limit = rawLimit * unit;
    distance = rawDistance * unit;
    speed = rawEnd * unit;
    dir[0] = d->dir[0];
    dir[2] = d->dir[2];
    *(int *)&dir[3] = 0;

    vecCopy4_Metropolis(p->pos, p->pos);
    t = 1.0f - (float)p->time / d->lifetime;
    if (!(d->flags & 1)) {
        p->color = vaColorLerpFunc_Metropolis(0x103080, d->color, t) | (d->alpha << 24);
        speed = start + (speed - start) * t;
        p->scale = d->small + (d->large - d->small) * t;
    } else {
        float fade = easeSquare_Metropolis(t);
        p->color = d->color | ((int)(d->alpha - d->alpha * fade) << 24);
    }

    if (!(d->flags & 2)) {
        vecScale_Metropolis(step, dir, speed);
        distance += speed;
        storeLoadedSumXYZ(p->pos, p->pos, step);
        if (distance <= limit)
            d->distance = (int)(distance * 128.0f);
        else {
            d->flags |= 2;
            vecScale_Metropolis(step, dir, limit - distance);
            storeLoadedSumXYZ(p->pos, step, p->pos);
        }
    }

    p->angle += d->spin;
    if (vaFastDecTimeShort_Metropolis(&p->time)) {
        if (!(d->flags & 1)) {
            d->flags |= 1;
            d->lifetime = 20;
            p->time = 20;
        } else
            vaDeletePart_Metropolis(p);
    }
}
