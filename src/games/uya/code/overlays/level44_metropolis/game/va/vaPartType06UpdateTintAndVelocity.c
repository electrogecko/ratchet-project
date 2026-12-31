// shelf-compile-profile: g8_opt_stack_vu0_fpu2_parttint_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x80
    /* 0x00 */ Vector force;
    /* 0x10 */ Vector minimum;
    /* 0x20 */ Vector maximum;
    /* 0x30 */ float growth;
    /* 0x34 */ float spin;
    /* 0x38 */ float fade;
    /* 0x3c */ float bounce;
    /* 0x40 */ float limit;
    /* 0x44 */ float alphaMin;
    /* 0x48 */ float alphaMax;
    /* 0x4c */ float step[3];
    /* 0x58 */ float low[3];
    /* 0x64 */ float high[3];
    /* 0x70 */ unsigned flags;
    /* 0x74 */ float minScale;
    /* 0x78 */ float maxScale;
    /* 0x7c */ u8 *owner;
} Config;

typedef struct { // 0x1c
    /* 0x00 */ float velocity[3];
    /* 0x0c */ Config *cfg;
    /* 0x10 */ float alpha;
    /* 0x14 */ float angle;
    /* 0x18 */ u8 fraction[3];
    /* 0x1b */ u8 reverse;
} Data;

typedef struct { // 0x40
    /* 0x00 */ unsigned pad;
    /* 0x04 */ unsigned color;
    /* 0x08 */ u8 angle;
    /* 0x09 */ u8 gap;
    /* 0x0a */ short time;
    /* 0x0c */ float scale;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Part;

extern Vector D_0025BA40;
extern int vaCollLineFix_Metropolis(float *, float *, int, Part *, int);
extern void vecRejectFromDirectionScaled_Metropolis(float *, float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void matrixFromEuler4x4_Metropolis(float *, float *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern void func_00452238(float *, float *, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(Part *);

void func_0048ACC8(unsigned char *part)
{
    Part *p = (Part *)part;
    Data *d = &p->data;
    Vector pos, temp, velocity, offset, matrix[4];
    Config *cfg;

    /* Only xyz are initialized before the full quadword copy. */
    __asm__ ("" : "=m"(pos[3]));
    pos[0] = p->pos[0] + d->velocity[0];
    pos[1] = p->pos[1] + d->velocity[1];
    pos[2] = p->pos[2] + d->velocity[2];
    cfg = d->cfg;

    if ((cfg->flags & 1) && vaCollLineFix_Metropolis(p->pos, pos, 4, p, 0)) {
        velocity[0] = d->velocity[0];
        velocity[1] = d->velocity[1];
        velocity[2] = d->velocity[2];
        vecRejectFromDirectionScaled_Metropolis(temp, velocity, D_0025BA40, cfg->bounce);
        d->velocity[0] = temp[0];
        d->velocity[1] = temp[1];
        d->velocity[2] = temp[2];
        vecNormalizeToLength_Metropolis(offset, D_0025BA40, .055f);
        storeLoadedSumXYZ(p->pos, (float *)((unsigned)D_0025BA40 - 32), offset);
    } else {
        *(UyaQuadword *)p->pos = *(UyaQuadword *)pos;
    }

    /* Each channel combines the packed color byte and a fractional byte. */
    if (cfg->flags & 2) {
        float r = (int)(((p->color & 255) << 8) | d->fraction[0]) / 65535.f;
        float g = (int)((p->color & 0xff00) | d->fraction[1]) / 65535.f;
        float b = (int)(((p->color >> 8) & 0xff00) | d->fraction[2]) / 65535.f;

        if (d->reverse & 0x10)
            r -= cfg->step[0];
        else
            r += cfg->step[0];
        if (d->reverse & 0x20)
            g -= cfg->step[1];
        else
            g += cfg->step[1];
        if (d->reverse & 0x40)
            b -= cfg->step[2];
        else
            b += cfg->step[2];

        if (r > cfg->high[0]) {
            r = cfg->high[0];
            if (cfg->flags & 0x100)
                d->reverse ^= 0x10;
        }
        if (r < cfg->low[0]) {
            r = cfg->low[0];
            if (cfg->flags & 0x10)
                d->reverse ^= 0x10;
        }
        if (g > cfg->high[1]) {
            g = cfg->high[1];
            if (cfg->flags & 0x200)
                d->reverse ^= 0x20;
        }
        if (g < cfg->low[1]) {
            g = cfg->low[1];
            if (cfg->flags & 0x20)
                d->reverse ^= 0x20;
        }
        if (b > cfg->high[2]) {
            b = cfg->high[2];
            if (cfg->flags & 0x400)
                d->reverse ^= 0x40;
        }
        if (b < cfg->low[2]) {
            b = cfg->low[2];
            if (cfg->flags & 0x40)
                d->reverse ^= 0x40;
        }

        {
            int red = (int)(r * 255.f), green = (int)(g * 255.f);
            int blue = (int)(b * 255.f), alpha = (int)(d->alpha * 255.f);
            d->fraction[0] = (int)(r * 65535.f);
            d->fraction[1] = (int)(g * 65535.f);
            d->fraction[2] = (int)(b * 65535.f);
            p->color = (u8)red | ((u8)green << 8) | ((u8)blue << 16) |
                ((unsigned)alpha << 24);
        }
    } else if (cfg->flags & 4) {
        p->color = (p->color & 0xffffff) | ((unsigned)(int)(d->alpha * 255.f) << 24);
    }

    if (cfg->flags & 4) {
        if (d->reverse & 0x80)
            d->alpha -= cfg->fade;
        else
            d->alpha += cfg->fade;
        if (d->alpha > cfg->alphaMax) {
            d->alpha = cfg->alphaMax;
            if (cfg->flags & 0x800)
                d->reverse ^= 0x80;
        }
        if (d->alpha < cfg->alphaMin) {
            d->alpha = cfg->alphaMin;
            if (cfg->flags & 0x80)
                d->reverse ^= 0x80;
        }
    }

    p->angle = (int)(d->angle * 255.f);
    if (cfg->flags & 8) {
        pos[0] = d->velocity[0];
        pos[1] = d->velocity[1];
        pos[2] = d->velocity[2];
        if (cfg->flags & 0x8000) {
            matrixFromEuler4x4_Metropolis(matrix[0], (float *)(cfg->owner + 240));
            vecTransformByMatrix4_Metropolis(temp, cfg->force, matrix[0]);
        } else {
            *(UyaQuadword *)temp = *(UyaQuadword *)cfg->force;
        }
        storeLoadedSumXYZ(pos, pos, temp);
        func_00452238(pos, pos, cfg->limit);
        d->velocity[0] = pos[0];
        d->velocity[1] = pos[1];
        d->velocity[2] = pos[2];
    }

    p->scale += cfg->growth;
    if (p->scale < cfg->minScale)
        p->scale = cfg->minScale;
    if (p->scale > cfg->maxScale)
        p->scale = cfg->maxScale;
    d->angle += cfg->spin;

    if (d->alpha <= 0.f || vaFastDecTimeShort_Metropolis(&p->time) ||
        p->pos[0] < cfg->minimum[0] || p->pos[1] < cfg->minimum[1] || p->pos[2] < cfg->minimum[2] ||
        p->pos[0] > cfg->maximum[0] || p->pos[1] > cfg->maximum[1] || p->pos[2] > cfg->maximum[2])
        vaDeletePart_Metropolis(p);
}
