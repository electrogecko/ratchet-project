// shelf-compile-profile: g8_opt_stack_vu0_axisopacity_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x100
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ signed char state;
    /* 0x21 */ char gap[159];
    /* 0xc0 */ Vector matrix[4];
} Moby;

typedef struct { // 0x20
    /* 0x00 */ Moby *moby;
    /* 0x04 */ int joint;
    /* 0x08 */ int pad;
    /* 0x0c */ u8 mode;
    /* 0x0d */ u8 spin;
    /* 0x0e */ u8 depth;
    /* 0x0f */ u8 relative;
    /* 0x10 */ Vector offset;
} Data;

typedef struct { // 0x40
    /* 0x00 */ unsigned pad;
    /* 0x04 */ unsigned color;
    /* 0x08 */ u8 angle;
    /* 0x09 */ u8 gap;
    /* 0x0a */ short time;
    /* 0x0c */ float size;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Part;

extern Vector D_00249FC0;
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(Part *);
extern void mobyBuildJointWorldMatrix_Metropolis(Moby *, int, float *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern float vecDot3_Metropolis(float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

static inline void flip(float *out)
{
    UyaQuadword v = loadVector(out);
    __asm__ ("vsub.xyz %0,vf0,%0" : "+j"(v));
    storeVector(out, v);
}

void vaPartType59UpdateOptionalLifetimeVu_Metropolis(unsigned char *part)
{
    Part *p = (Part *)part;
    Data *d = &p->data;
    Moby *m;
    Vector matrix[4];
    float alpha;

    if (p->time >= 0 && vaFastDecTimeShort_Metropolis(&p->time)) {
        vaDeletePart_Metropolis(p);
        return;
    }

    m = d->moby;
    if (m) {
        if (m->state < 0) {
            vaDeletePart_Metropolis(p);
            return;
        }

        if (d->joint >= 0) {
            mobyBuildJointWorldMatrix_Metropolis(m, d->joint, matrix[0]);
            vecTransformByMatrix3_Metropolis(p->pos, d->offset, matrix[0]);
            storeLoadedSumXYZ(p->pos, p->pos, matrix[3]);
            p->pos[3] = 0.f;
        } else {
            *(UyaQuadword *)p->pos = *(UyaQuadword *)m->pos;
            vecTransformByMatrix3_Metropolis(matrix[0], d->offset, m->matrix[0]);
            storeLoadedSumXYZ(p->pos, p->pos, matrix[0]);

            if (d->depth) {
                storeLoadedDifferenceXYZ(matrix[1], p->pos, D_00249FC0);
                p->angle = (int)(vecDot3_Metropolis(matrix[1], (float *)((unsigned)D_00249FC0 + 32)) * 6.f);
            }

            if (d->mode) {
                /* Modes outside 1..7 retain the existing stack vector. */
                __asm__ ("" : "=m"(matrix[2]));
                switch (d->mode) {
                case 1:
                    storeLoadedDifferenceXYZ(matrix[2], p->pos, m->pos);
                    vecNormalizeToLength_Metropolis(matrix[2], matrix[2], 1.f);
                    break;
                case 2:
                    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)m->matrix[0];
                    break;
                case 3:
                    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)m->matrix[0];
                    flip(matrix[2]);
                    break;
                case 4:
                    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)m->matrix[1];
                    break;
                case 5:
                    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)m->matrix[1];
                    flip(matrix[2]);
                    break;
                case 6:
                    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)m->matrix[2];
                    break;
                case 7:
                    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)m->matrix[2];
                    flip(matrix[2]);
                    break;
                }

                storeLoadedDifferenceXYZ(matrix[1], p->pos, D_00249FC0);
                vecNormalizeToLength_Metropolis(matrix[1], matrix[1], 1.f);
                alpha = -vecDot3_Metropolis(matrix[1], matrix[2]);
                alpha = .05f + alpha * 1.25f;
                if (alpha < 0.f)
                    p->color &= 0x05ffffff;
                else {
                    if (alpha > 1.f)
                        alpha = 1.f;

                    if (d->relative) {
                        int value = (int)(((p->color & 0xff000000) >> 24) * alpha);
                        p->color = (p->color & 0xffffff) | ((unsigned)value << 24);
                    } else
                        p->color = (p->color & 0xffffff) | ((unsigned)(int)(alpha * 255.f) << 24);
                }
            }
        }
    } else {
        *(UyaQuadword *)p->pos = *(UyaQuadword *)d->offset;
    }

    p->size *= d->offset[3];
    p->angle += d->spin;
}
