// shelf-compile-profile: g8_opt_stack_noczd_vu0_fpu2_driftchildren_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x20
    /* 0x00 */ Vector velocity;
    /* 0x10 */ unsigned color;
    /* 0x14 */ unsigned target;
    /* 0x18 */ u8 spin;
    /* 0x19 */ u8 flags;
    /* 0x1a */ u8 depth;
    /* 0x1b */ u8 lifetime;
    /* 0x1c */ float scale;
} Data;

typedef struct { // 0x40
    /* 0x00 */ u8 pad[3];
    /* 0x03 */ u8 mode;
    /* 0x04 */ unsigned color;
    /* 0x08 */ u8 angle;
    /* 0x09 */ u8 gap;
    /* 0x0a */ short time;
    /* 0x0c */ float size;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Part;

extern Vector D_00249FC0;
extern float D_002481C8;
extern void vecScale_Metropolis(float *, const float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern u8 *vaPartType0bSpawn_Metropolis(const float *, const float *, unsigned, unsigned, int, int, int, int, float, float);
extern float vecDistance_Metropolis(const float *, const float *);
/* Only the low packed color word of the EE result is used. */
extern unsigned vaColorLerpFunc_Metropolis(unsigned, unsigned, float);
extern int vaFastDecTimeByte_Metropolis(u8 *);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaDeletePart_Metropolis(Part *);

void vaPartType0bUpdateDampedVelocityDrift_Metropolis(unsigned char *part)
{
    Part *p = (Part *)part;
    Data *d = &p->data;

    p->angle++;
    if ((d->flags ^ 1) & 1) {
        storeLoadedSumXYZ(p->pos, p->pos, d->velocity);
        if (d->flags & 4)
            d->velocity[2] += .00272222236f;
        vecScale_Metropolis(d->velocity, d->velocity, (d->flags & 2) ? .6f : .8f);

        if (p->time == (int)(d->lifetime * .85f) && d->depth < 2 && !(d->flags & 4)) {
            int i;

            for (i = 4; i >= 0; i--) {
                int time = (int)(d->lifetime * randomFloatRange_Metropolis(.9f, 1.1f));
                int spin = d->spin;
                float spread = randomFloatRange_Metropolis(.85f, 1.f);

                vaPartType0bSpawn_Metropolis(p->pos, d->velocity, d->color, d->target,
                   time, spin, d->depth + 1, d->flags,
                   d->scale, d->velocity[3] * spread);
            }
        }
        if (!(d->flags & 4)) {
            /* The larger root gives the size at this point in the lifetime. */
            float life = d->lifetime;
            float scale = d->scale;
            float b = (life * 8.f - life * 3.f * scale) / (8.f * scale * scale + 8.f * scale);
            float a = (life * 3.f + b * 8.f * scale) / (-8.f * scale);
            float root = b * b - 4.f * a * (life - p->time);
            float low;
            float high;
            float dist;

            __asm__ ("sqrt.s %0,%1" : "=f"(root) : "f"(root));
            high = (-b + root) / (a + a);
            low = (-b - root) / (a + a);
            p->size = low < high ? high : low;
            dist = vecDistance_Metropolis(p->pos, D_00249FC0);
            if (dist < 10.f)
                p->size *= dist * .075f + .25f;
        }

        if (d->flags & 2)
            p->color = vaColorLerpFunc_Metropolis(d->color, 0xfffffff, (float)p->time / d->lifetime);
        else
            p->color = vaColorLerpFunc_Metropolis(d->target, d->color, (float)p->time / d->lifetime);
        vaFastDecTimeByte_Metropolis(&d->spin);
        if (vaFastDecTimeShort_Metropolis(&p->time)) {
            if (d->flags & 2) {
                d->lifetime = p->time = d->lifetime * 3;
                d->flags = (d->flags & ~2) | 4;
                vecNormalizeToLength_Metropolis(d->velocity, d->velocity, d->velocity[3] * randomFloatRange_Metropolis(1.6f, 2.f));
            } else {
                int ticks;

                d->color = d->target;
                d->target = p->mode == 72 ? 0 : 0xf2f3f3f;
                d->flags |= 1;
                ticks = randomIntRangeInclusive_Metropolis(d->lifetime * 2, d->lifetime * 3);
                if (d->flags & 8)
                    ticks *= 5;
                d->lifetime = ticks;
                p->time = d->lifetime;
            }
        }
    } else {
        int last = (int)(d->lifetime * .75f) + 1;
        int first = (int)(d->lifetime * .25f) + 1;

        d->velocity[2] += .00083333335f;
        storeLoadedSumXYZ(p->pos, p->pos, d->velocity);
        vecScale_Metropolis(d->velocity, d->velocity, .98f);
        if (p->time > last)
            p->color = vaColorLerpFunc_Metropolis(d->target, d->color, (float)(p->time - last) / first);
        else if (p->mode == 72)
            p->time = 0;
        else
            p->color = (p->color & 0xffffff) | ((unsigned)(p->time * 15 / last) << 24);

        if (D_002481C8 > 1.f)
            vaFastDecTimeShort_Metropolis(&p->time);
        if (vaFastDecTimeShort_Metropolis(&p->time))
            vaDeletePart_Metropolis(p);
    }
}
