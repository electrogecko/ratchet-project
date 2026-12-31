// shelf-compile-profile: g8_opt_stack_vu0_axisfade_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x20
    /* 0x00 */ Vector velocity;
    /* 0x10 */ float red;
    /* 0x14 */ float green;
    /* 0x18 */ float blue;
    /* 0x1c */ float alpha;
} Data;

typedef struct { // 0x40
    /* 0x00 */ unsigned pad;
    /* 0x04 */ unsigned color;
    /* 0x08 */ unsigned char angle;
    /* 0x09 */ unsigned char gap;
    /* 0x0a */ short time;
    /* 0x0c */ float scale;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Part;

extern Vector D_0025BA20;
extern int D_00242B3C;
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void vecScale_Metropolis(float *, float *, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(Part *);
extern unsigned packColorRgba8_Metropolis(float, float, float, float);

void vaPartType19UpdateCollisionColorFade_Metropolis(unsigned char *part)
{
    Part *p = (Part *)part;
    Data *d;
    float r, g, b;
    int reverse;
    Vector pos, axis;

    if (!p)
        return;

    /* A negative component swaps the red and green fade rates. */
    d = &p->data;
    r = d->red;
    g = d->green;
    b = d->blue;
    reverse = 0;
    if (r < 0.f || g < 0.f || b < 0.f) {
        r = -r;
        g = -g;
        b = -b;
        reverse = 1;
    }

    /* The fourth velocity component is also the vertical offset. */
    p->pos[2] -= d->velocity[3];
    d->alpha += 0.f;
    p->scale += -100.f;
    storeLoadedSumXYZ(pos, p->pos, d->velocity);

    if (d->velocity[0] != 0.f || d->velocity[1] != 0.f || d->velocity[2] != 0.f) {
        if (vaCollLineFix_Metropolis(p->pos, pos, 6, 0, 0)) {
            *(UyaQuadword *)p->pos = *(UyaQuadword *)D_0025BA20;
            clearQuadword(d->velocity);
            p->scale += p->scale;
        } else {
            *(UyaQuadword *)p->pos = *(UyaQuadword *)pos;
            if (D_00242B3C) {
                effectMotionGetMovementAxisVector_Metropolis(p->pos, axis, 0);
                {
                    float scale = d->velocity[3];
                    if (scale != 0.f)
                        scale = -scale;
                    else
                        scale = .0063f;
                    vecScale_Metropolis(axis, axis, scale);
                }
                storeLoadedSumXYZ(d->velocity, d->velocity, axis);
            } else {
                if (d->velocity[3] != 0.f)
                    d->velocity[2] += d->velocity[3];
                else
                    d->velocity[2] += -.0063f;
            }
        }
    }

    /* The bounds check uses the proposed position even on contact. */
    if (d->alpha <= 0.f || vaFastDecTimeShort_Metropolis(&p->time) || p->scale < 0.f ||
        pos[0] < .01f || pos[1] < .01f || pos[2] < .01f) {
        vaDeletePart_Metropolis(p);
        return;
    }

    if (!reverse) {
        r += -.01f;
        if (r < 0.f)
            r = 0.f;
        g += -.03001f;
        if (g < 0.f)
            g = 0.f;
    } else {
        g += -.01f;
        if (g < 0.f)
            g = 0.f;
        r += -.03001f;
        if (r < 0.f)
            r = 0.f;
    }
    b += -.05f;
    if (b < 0.f)
        b = 0.f;
    d->alpha += 0.f;
    if (d->alpha < 0.f)
        d->alpha = 0.f;

    p->color = packColorRgba8_Metropolis(r, g, b, d->alpha);
    if (reverse > 0) {
        d->red = -r;
        d->green = -g;
        d->blue = -b;
    } else {
        d->red = r;
        d->green = g;
        d->blue = b;
    }
    p->angle--;
}
