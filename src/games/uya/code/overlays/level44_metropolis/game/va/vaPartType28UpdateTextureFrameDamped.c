// shelf-compile-profile: g8_opt_stack_vu0_fpu2_texturereflect_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x20
    /* 0x00 */ Vector velocity;
    /* 0x10 */ float rotation;
    /* 0x14 */ short age;
    /* 0x16 */ short fade;
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 scale;
    /* 0x1a */ u8 pad[2];
    /* 0x1c */ void *owner;
} Data;

typedef struct { // 0x40
    /* 0x00 */ u8 pad[2];
    /* 0x02 */ u8 texture;
    /* 0x03 */ u8 gap;
    /* 0x04 */ unsigned color;
    /* 0x08 */ u8 angle;
    /* 0x09 */ u8 gap2;
    /* 0x0a */ short time;
    /* 0x0c */ float size;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Part;

typedef struct { // 0x30
    /* 0x00 */ Vector dir;
    /* 0x10 */ void *owner;
    /* 0x14 */ int mode;
    /* 0x18 */ int pad;
    /* 0x1c */ float scale;
    /* 0x20 */ int active;
} Hit;

extern u8 *D_00293008[];
extern int vaFastDecTimeShort_Metropolis(short *);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern Part *vaPartType28SpawnTextureFrameDamped_Metropolis(float *, float *, u8, void *, int, int);
extern Vector D_0025BA20[];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, Hit *);
extern void vaDeletePart_Metropolis(Part *);

void vaPartType28UpdateTextureFrameDamped_Metropolis(unsigned char *part)
{
    Part *p = (Part *)part;
    Data *d = &p->data;
    Vector end;
    Vector start;
    Hit hit;
    int collided;
    float alpha;
    float sign;

    if (p->time && vaFastDecTimeShort_Metropolis(&p->time)) {
        float spread;
        Part *child;

        /* Split the particle and perturb the two velocities independently. */
        d->flags |= 0x88;
        spread = p->size / (d->scale * .03125f * 900000.f);
        p->size *= .8f;
        vecScale_Metropolis(end, d->velocity, randomFloatRange_Metropolis(.5f, .7f));
        start[0] = p->pos[0] + randomFloatRange_Metropolis(-spread, spread);
        start[1] = p->pos[1] + randomFloatRange_Metropolis(-spread, spread);
        start[2] = p->pos[2] + randomFloatRange_Metropolis(-spread, spread);
        end[0] += randomFloatRange_Metropolis(-d->velocity[0] * .2f, d->velocity[0] * .2f);
        end[1] += randomFloatRange_Metropolis(-d->velocity[1] * .2f, d->velocity[1] * .2f);
        end[2] += randomFloatRange_Metropolis(-d->velocity[2] * .2f, 0.f);

        child = vaPartType28SpawnTextureFrameDamped_Metropolis(start, end, (d->flags & 0x10) | 0x88,
            d->owner, d->scale, 128);
        if (child) {
            child->time = 2;
            child->size = p->size;
        }

        vecScale_Metropolis(d->velocity, d->velocity, randomFloatRange_Metropolis(.5f, .7f));
        d->velocity[0] += randomFloatRange_Metropolis(-d->velocity[0] * .2f, d->velocity[0] * .2f);
        d->velocity[1] += randomFloatRange_Metropolis(-d->velocity[1] * .2f, d->velocity[1] * .2f);
        d->velocity[2] += randomFloatRange_Metropolis(-d->velocity[2] * .2f, 0.f);
        p->pos[0] += randomFloatRange_Metropolis(-spread, spread);
        p->pos[1] += randomFloatRange_Metropolis(-spread, spread);
        p->pos[2] += randomFloatRange_Metropolis(-spread, spread);
    }

    p->texture = (*D_00293008)[(p->time + d->fade + (p->texture - (*D_00293008)[0])) & 7];
    collided = 0;
    __asm__ ("" ::: "memory");
    storeLoadedSumXYZ(end, p->pos, d->velocity);
    if (d->age >= 4)
        storeLoadedDifferenceXYZ(start, p->pos, d->velocity);
    else
        *(UyaQuadword *)start = *(UyaQuadword *)p->pos;

    /* Retail scales the existing stack vector before setting the hit fields. */
    __asm__ ("" : "=m"(hit));
    vecScale_Metropolis(hit.dir, hit.dir, .01f);
    if (d->flags & 8) {
        if (!(p->color & 0xff000000)) {
            vaDeletePart_Metropolis(p);
            return;
        }
        d->flags |= 8;
        if (!(d->flags & 0x10))
            collided = vaCollLineFix_Metropolis(start, end, 4, d->owner, 0) != 0;
    } else {
        hit.owner = d->owner;
        hit.mode = 0x10001;
        hit.scale = 1.f;
        *(UyaQuadword *)hit.dir = *(UyaQuadword *)d->velocity;
        if (d->flags & 0x40)
            clearQuadword(hit.dir);
        hit.active = 1;
        if (!(d->flags & 0x10))
            collided = vaCollLineFix_Metropolis(start, end, 0, d->owner, &hit) != 0;
    }

    if (collided) {
        Vector push;

        /* Use the contact normal for reflection, then push away from the surface. */
        vecNormalizeToLength_Metropolis(push, D_0025BA20[2], 1.f);
        vecReflectAcrossNormalIfIncoming_Metropolis(d->velocity, d->velocity, D_0025BA20[2]);

        vecScale_Metropolis(d->velocity, d->velocity, .02f);
        vecNormalizeToLength_Metropolis(push, D_0025BA20[2], .055f);
        storeSumXYZ(p->pos, D_0025BA20[0], push);
        if (p->size < 200000.f && !(d->flags & 8))
            p->size += p->size;
        d->flags |= 8;
    } else
        *(UyaQuadword *)p->pos = *(UyaQuadword *)end;

    if (d->flags & 8) {
        d->fade++;
        p->size -=
            (d->scale * .03125f * 270000.f - d->scale * .03125f * 30000.f) / 18.f * 1.25f;
        if (p->size <= 0.f) {
            vaDeletePart_Metropolis(p);
            return;
        }
    } else {
        p->size +=
            (d->scale * .03125f * 270000.f - d->scale * .03125f * 30000.f) / 18.f;
    }

    alpha = d->age / 18.f * .00444444455f + .08f;
    if (alpha < 0.f)
        alpha = 0.f;
    if (alpha > .08f)
        alpha = .08f;
    if (d->flags & 8)
        alpha /= d->fade / 7.f + 1.f;
    p->color = (p->color & 0xffffff) | ((unsigned)(int)(alpha * 256.f) << 24);
    d->velocity[2] += .008f;
    if (d->age >= 26 || (d->flags & 8)) {
        d->velocity[0] *= .95f;
        d->velocity[1] *= .95f;
    }

    sign = (d->flags & 1) ? 1.f : -1.f;
    if (d->flags & 8) {
        d->velocity[2] += .008f;
        d->rotation += sign * -.01f / d->fade;
    } else {
        d->rotation += sign * -.01f;
    }
    if (d->rotation > 1.f)
        d->rotation -= 1.f;
    if (d->rotation < 0.f)
        d->rotation += 1.f;
    p->angle = (int)(d->rotation * 256.f);
}
