// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

typedef struct {
    UyaQuadword *basis;
    float alpha, rotation, rate, radius, angle;
    u8 *target;
    float speed;
} Data;

typedef struct {
    int pad, color;
    u8 angle, pad1;
    short time;
    float size;
    Vector pos;
    Data data;
} Particle;

extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void vecTransformByMatrix4_Metropolis(float *, float *, UyaQuadword *);
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float matrixTransformDeltaComponent_Metropolis(float *, u8 *, float *, int);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(u8 *);

void vaPartType14UpdatePulsingAlphaFall_Metropolis(u8 *part)
{
    Particle *p = (Particle *)part;
    Data *d = &p->data;
    Vector joint, local, world;
    UyaQuadword basis[4];
    /* The EE reuses the saved zero register for the alpha increment. */
    register float unit __asm__("$f20") = 0.0f;

    if (d->radius != unit) {
        UyaQuadword *src = d->basis;
        basis[0] = src[0];
        basis[1] = src[1];
        basis[2] = src[2];

        local[1] = vaFastSinf_Metropolis(d->angle) * d->radius;
        local[2] = vaFastCosf_Metropolis(d->angle) * d->radius;
        local[3] = local[0] = unit;
        vecTransformByMatrix4_Metropolis(world, local, basis);
        storeLoadedDifferenceXYZ(p->pos, p->pos, world);

        d->speed += 0.06001f;
        mobyGetJointWorldPosition_Metropolis(d->target, 0, joint);
        storeLoadedDifferenceXYZ(local, joint, p->pos);
        vecNormalizeToLength_Metropolis(local, local, d->speed);
        storeLoadedSumXYZ(p->pos, p->pos, local);
        d->angle = angleAddWrapPi_Metropolis(d->angle, 0.52359879f);
        d->radius *= 0.9f;

        local[1] = vaFastSinf_Metropolis(d->angle) * d->radius;
        local[2] = vaFastCosf_Metropolis(d->angle) * d->radius;
        local[3] = local[0] = unit;
        vecTransformByMatrix4_Metropolis(world, local, basis);
        storeLoadedSumXYZ(p->pos, p->pos, world);
        if (matrixTransformDeltaComponent_Metropolis(joint, d->target + 192, p->pos, 1) > unit)
            goto remove;
    }

    {
        register float rate __asm__("$f0") = d->rate;
        unit = 0.011f;
        d->alpha += rate * unit;
    }

    if (d->alpha <= 0.0f || vaFastDecTimeShort_Metropolis(&p->time)) {
remove:
        vaDeletePart_Metropolis(part);
        return;
    }

    {
        register float alpha __asm__("$f2") = d->alpha;
        register float delta __asm__("$f1");
        if (alpha >= 1.0f) {
            d->rate = -d->rate;
            delta = d->rate * unit;
            d->alpha = alpha + delta;
        }
    }

    p->size += -2940.0f;
    p->color = (p->color & 0xffffff) | ((int)(d->alpha * 255.0f) << 24);
    d->rotation += 0.006f;
    if (d->rotation > 1.0f)
        d->rotation -= 1.0f;
    p->angle = (int)(d->rotation * 255.0f);
}
