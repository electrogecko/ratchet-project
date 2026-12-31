// shelf-compile-profile: g8_opt_stack_vu0_fpu1_chainproj_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Part Part;

typedef struct { // 0x08
    /* 0x00 */ int pad;
    /* 0x04 */ short hit;
    /* 0x06 */ short flags;
} LinkFields;

typedef struct { // 0x20
    /* 0x00 */ Vector velocity;
    /* 0x10 */ Part *prev;
    /* 0x14 */ Part *next;
    /* 0x18 */ union {
        LinkFields fields;
        unsigned long packed;
    } state;
} Data;

struct Part { // 0x40
    /* 0x00 */ int pad;
    /* 0x04 */ unsigned color;
    /* 0x08 */ unsigned char angle;
    /* 0x09 */ unsigned char gap[7];
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
};

extern Vector D_0025BA30, D_0025BA40, D_00249FC0;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern int vaCollsphereFix_Metropolis(float *, int, int, float);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);
extern void vaDeletePart_Metropolis(Part *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern float vaFastArcTan_Metropolis(float, float);

void func_0048E9C8(unsigned char *part)
{
    Part *p = (Part *)part;
    Vector pos, delta, sum;
    Data *d = &p->data;
    Part *next;
    Data *link;
    float n, fade;

    if (d->state.fields.flags != 255) {
        if ((*(unsigned char *)&d->state.fields.flags ^ 1) & 1) {
            next = d->next;
            link = next ? &next->data : 0;
            clearQuadword(sum);
            n = 2.f;
            fade = .15f;

            /* Follow moving links until a contact or a fixed link ends the sum. */
            if (!d->state.fields.hit) {
                while (next && !(link->state.packed & 0x1ffff00000000UL)) {
                    storeLoadedDifferenceXYZ(pos, next->pos, p->pos);
                    vecNormalizeToLength_Metropolis(pos, pos, .2f / (n * n));
                    storeLoadedSumXYZ(sum, sum, pos);
                    n += 1.f;
                    fade *= .999f;
                    next = link->next;
                    if (next)
                        link = &next->data;
                }
            }

            fade = .15f - fade + 1.07f;
            if (!link || !link->state.fields.hit)
                storeLoadedSumXYZ(d->velocity, d->velocity, sum);
            else
                vecScale_Metropolis(d->velocity, d->velocity, .5f);
            if (d->next)
                vecScale_Metropolis(d->velocity, d->velocity, fade);
            else
                vecScale_Metropolis(d->velocity, d->velocity, .97f);
            d->velocity[2] -= .02f;
            storeLoadedSumXYZ(pos, p->pos, d->velocity);
        } else {
            *(UyaQuadword *)pos = *(UyaQuadword *)p->pos;
        }

        /* Keep the link close to its predecessor before collision response. */
        if (d->prev) {
            storeLoadedDifferenceXYZ(sum, pos, d->prev->pos);
            if (__builtin_fabsf(vecLength_Metropolis(sum) - .15f) > .1f) {
                vecNormalizeToLength_Metropolis(sum, sum, .15f);
                storeLoadedSumXYZ(pos, sum, d->prev->pos);
            }

            if (vaCollsphereFix_Metropolis(pos, 0, 0, .15f)) {
                if (!d->state.fields.hit)
                    *(UyaQuadword *)pos = *(UyaQuadword *)D_0025BA30;
                else
                    *(UyaQuadword *)pos = *(UyaQuadword *)p->pos;
                d->state.fields.hit = 1;
            } else {
                d->state.fields.hit = 0;
            }

            if (d->state.fields.hit) {
                vecReflectAcrossNormalIfIncoming_Metropolis(d->velocity, d->velocity, D_0025BA40);
                vecScale_Metropolis(d->velocity, d->velocity, .95f);
            } else {
                storeLoadedDifferenceXYZ(delta, pos, p->pos);
                storeLoadedSumXYZ(d->velocity, d->velocity, delta);
                vecScale_Metropolis(d->velocity, d->velocity, .5f);
            }
            storeLoadedDifferenceXYZ(delta, pos, p->pos);
            storeLoadedSumXYZ(d->velocity, d->velocity, delta);
            vecScale_Metropolis(d->velocity, d->velocity, .5f);
        }

        *(UyaQuadword *)p->pos = *(UyaQuadword *)pos;
        if (d->state.fields.flags & 2) {
            int alpha = (p->color >> 24) - 2;
            if (alpha > 0)
                p->color = (p->color & 0xffffff) | ((unsigned)alpha << 24);
            else if (!d->next) {
                if (d->prev)
                    d->prev->data.next = 0;
                vaDeletePart_Metropolis(p);
                return;
            }
        }
    }

    /* Project both endpoints before converting their angle to a byte. */
    if (d->prev) {
        storeLoadedDifferenceXYZ(pos, d->prev->pos, D_00249FC0);
        vecTransformByMatrix4_Metropolis(pos, pos, (float *)((unsigned)D_00249FC0 - 128));
        vecScale_Metropolis(pos, pos, 1.f / pos[3]);
        storeLoadedDifferenceXYZ(delta, p->pos, D_00249FC0);
        vecTransformByMatrix4_Metropolis(delta, delta, (float *)((unsigned)D_00249FC0 - 128));
        vecScale_Metropolis(delta, delta, 1.f / delta[3]);
        storeLoadedDifferenceXYZ(pos, pos, delta);
        p->angle = (int)(vaFastArcTan_Metropolis(pos[0], pos[1]) * 128.f / 3.14159274f) - 32;
    }
}
