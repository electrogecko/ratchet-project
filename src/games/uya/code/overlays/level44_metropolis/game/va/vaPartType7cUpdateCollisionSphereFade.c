// shelf-compile-profile: g8_opt_stack_vu0_fpu2_spherefade_eeas_loop6_g1
// shelf-hoist-only: D_001D7E68 D_001D7E6C D_001D7E70 D_001D7E74 D_001D7E78 D_001D7E7C D_001D7E80

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

typedef struct { // 0x20
    /* 0x00 */ Vector velocity;
    /* 0x10 */ void *owner;
    /* 0x14 */ float size;
    /* 0x18 */ float endSize;
    /* 0x1c */ u8 alpha;
    /* 0x1d */ u8 collide;
    /* 0x1e */ u8 spawn;
} Data;

typedef struct { // 0x40
    /* 0x00 */ u8 pad[2];
    /* 0x02 */ u8 texture;
    /* 0x03 */ u8 type;
    /* 0x04 */ unsigned color;
    /* 0x08 */ u8 angle;
    /* 0x09 */ u8 gap;
    /* 0x0a */ short time;
    /* 0x0c */ float size;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Part;

extern float D_001D7E68, D_001D7E6C, D_001D7E70;
extern int D_001D7E74, D_001D7E78, D_001D7E7C;
extern u8 D_001D7E80;
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(Part *);
extern int randomIntMod_Metropolis(int);
extern u8 *vaPartType7cSpawnCollisionSphereFade_Metropolis(
    void *, const UyaQuadword *, const UyaQuadword *, int, int, u8, u8, u8, float, float, float);
extern void func_0047B998(float *, float);
extern float vaFastArcTan_Metropolis(float, float);
extern float randomFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vecLength3_Metropolis(float *);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern int vaCollMobysSphereFix_Metropolis(float *, int, void *, int, float);

void vaPartType7cUpdateCollisionSphereFade_Metropolis(unsigned char *part)
{
    Part *p = (Part *)part;
    Data *d;
    Vector origin, velocity;
    float inverse, t, radius;
    u8 alpha;

    if (vaFastDecTimeShort_Metropolis(&p->time)) {
        vaDeletePart_Metropolis(p);
        return;
    }

    d = &p->data;
    p->angle += D_001D7E80;
    inverse = p->pos[3];
    t = p->time * inverse;
    alpha = (int)(d->alpha * t);
    p->color = (p->color & 0xffffff) | ((unsigned)alpha << 24);
    p->size = d->endSize + (d->size - d->endSize) * t;
    radius = p->size / 500000.f;

    /* The fourth velocity component holds the optional floor height. */
    if (d->velocity[3] > 0.f && d->velocity[2] < 0.f) {
        float floor = d->velocity[3] + radius;
        float step = floor - p->pos[2];
        if (d->velocity[2] * 5.f < step)
            d->velocity[2] = step / 5.f;
        storeLoadedSumXYZ(p->pos, p->pos, d->velocity);
        if (p->pos[2] < floor)
            p->pos[2] = floor;
    } else {
        storeLoadedSumXYZ(p->pos, p->pos, d->velocity);
    }

    if (d->spawn && !randomIntMod_Metropolis(d->spawn)) {
        u8 *child;
        if (!randomIntMod_Metropolis(D_001D7E7C)) {
            *(UyaQuadword *)origin = 0;
            origin[2] = radius * (1.f / 6.f);
            child = vaPartType7cSpawnCollisionSphereFade_Metropolis(
                d->owner, (UyaQuadword *)p->pos, (UyaQuadword *)origin,
                ((unsigned)(int)(t * 64.f) << 24) | 0x202020, 40, 0, 0, 1, 0.f, p->size, p->size * .8f);
            if (child)
                child[3] = 68;
        } else {
            float yaw, pitch, speed;
            int duration;
            *(UyaQuadword *)origin = *(UyaQuadword *)p->pos;
            func_0047B998(origin, radius);
            speed = D_001D7E6C * radius;
            yaw = vaFastArcTan_Metropolis(d->velocity[0], d->velocity[1]);
            yaw = angleAddWrapPi_Metropolis(yaw,
                randomFloatRange_Metropolis(-(D_001D7E70 * .017453292f), D_001D7E70 * .017453292f));
            pitch = vaFastArcTan_Metropolis(vecLength3_Metropolis(d->velocity), d->velocity[2]);
            pitch = angleAddWrapPi_Metropolis(pitch,
                randomFloatRange_Metropolis(0.f, D_001D7E70 * .017453292f));
            vecFromSphericalAngles_Metropolis(velocity, speed, yaw, pitch);
            duration = randomIntRangeInclusive_Metropolis(D_001D7E74, D_001D7E78);
            child = vaPartType7cSpawnCollisionSphereFade_Metropolis(
                d->owner, (UyaQuadword *)origin, (UyaQuadword *)velocity,
                p->color, duration, 0, 0, 0, 0.f, p->size, p->size * D_001D7E68);
            if (child)
                child[2] = p->texture;
        }
    }

    if (d->collide && alpha >= 15) {
        int count = vaCollMobysSphereFix_Metropolis(p->pos, 1, d->owner, 0, radius);
        if (count > 0) {
            /* The original loop only consumes the positive hit count. */
            do {
                --count;
            } while (count);
        }
    }
    p->pos[3] = inverse;
}
