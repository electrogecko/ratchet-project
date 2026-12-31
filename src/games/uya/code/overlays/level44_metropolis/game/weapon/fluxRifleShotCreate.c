// shelf-compile-profile: g8_opt_stack_noczd_vu0_fpu2_cvtsrc_ps2eeas
// shelf-hoist-only: D_001DBB40 D_001D5A10

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector direction, origin, target;
    short age, life;
    float width;
    u8 mode, variant, slot, pad;
    u8 *player;
    short aimed, ticks;
    float step;
    int pad2, id;
    float distance;
} Shot;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, pad1[15];
    u8 opacity, active;
    short distance;
    unsigned short flags;
    u8 pad2[50];
    Shot *shot;
    u8 pad3[36];
    int owner, pad4, tag;
} Moby;

typedef struct {
    u8 pad[33];
    signed char upgrade;
    u8 pad2[2];
    float speed;
    u8 pad3[88];
} Weapon;

extern Weapon D_003BA090[];
extern int D_001DBB40, *D_001D5A10;
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int playerHasWeaponUpgradeBit_Metropolis(u8 *, int);
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void vecScale_Metropolis(float *, float *, float);
extern void fluxRifleShotBuildBasisVectors_Metropolis(Moby *, float *);
extern void fluxRifleShotInitImpactSlot_Metropolis(Moby *);
extern int fluxRifleShotCheckImpact_Metropolis(Moby *, float *);
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern void fluxRifleShotAddTrailSegment_Metropolis(Moby *, float *);
extern void fluxRifleShotUpdateDrawOrDelete_Metropolis(Moby *);

Moby *fluxRifleShotCreate_Metropolis(float *pos, float *direction, u8 *player, int id,
                                       int mode, int variant, float *target)
{
    Vector axis, start, point;
    Moby *obj = vaMobyCreateFunc_Metropolis(4247, 96);
    Shot *p;
    float *origin;
    Weapon *weapon;
    int i;
    register Moby *source __asm__("$4");
    register int one __asm__("$16");
    register u8 slot __asm__("$3");
    register int count __asm__("$19");

    if (obj) {
        p = obj->shot;
        origin = p->origin;
        p->player = player;
        obj->opacity = 255;
        obj->distance = 255;
        obj->active = 1;
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)pos;
        obj->state = 0;
        *(UyaQuadword *)p->direction = *(UyaQuadword *)direction;
        *(UyaQuadword *)origin = *(UyaQuadword *)pos;

        if (target) {
            p->aimed = 1;
            *(UyaQuadword *)p->target = *(UyaQuadword *)target;
            p->distance = vecDistanceSquared_Metropolis(origin, p->target);
        }

        if (playerHasWeaponUpgradeBit_Metropolis(player, 3))
            weapon = &D_003BA090[D_003BA090[3].upgrade];
        else {
            weapon = D_003BA090;
            __asm__ ("" : "+r"(weapon));
            weapon += 3;
        }

        p->ticks = 190.0f / (weapon->speed * (1.0f / 60.0f));
        p->life = 40;
        p->variant = variant;
        p->width = .025f;
        p->id = id;
        p->age = 0;
        p->mode = mode;
        p->step = 1.0f / p->ticks;

        obj->owner = *(int *)player;
        obj->flags = (obj->flags | 0x41) & 0xefff;
        obj->tag = 0;

        soundStopHandlesForOwner_Metropolis(obj, 1);
        effectMotionGetMovementAxisVector_Metropolis(obj->pos, axis, 1);
        vecScale_Metropolis(axis, axis, -1.0f);
        fluxRifleShotBuildBasisVectors_Metropolis(obj, axis);

        if ((unsigned)D_001DBB40 >= 10)
            D_001DBB40 = 0;
        /* The ten impact slots also set the interpolation denominator. */
        slot = D_001DBB40;
        count = 10;
        source = obj;
        one = 1;
        __asm__ ("" : "+r"(count), "+r"(slot), "+r"(source));
        __asm__ ("" : "+r"(one));
        p->slot = slot;
        D_001DBB40 = (D_001DBB40 + 1) % count;
        fluxRifleShotInitImpactSlot_Metropolis(source);

        if (mode == one || (player && !player[6676])) {
            UyaQuadword first = *(UyaQuadword *)pos;
            UyaQuadword end = loadVector(pos);

            __asm__ ("vadd.xyz %0,%0,%1"
                     : "+j"(end) : "j"(loadVector(direction)));
            *(UyaQuadword *)start = first;
            storeVector(obj->pos, end);

            if (fluxRifleShotCheckImpact_Metropolis(obj, start))
                obj->state = 2;

            if (p->mode != one && *D_001D5A10 == one) {
                register float *sample __asm__("$17");
                float denom;

                i = 0;
                denom = count;
                sample = point;

                for (; i < 10; ++i) {
                    vecLerp3_Metropolis(sample, start, obj->pos, (float)i / denom);
                    fluxRifleShotAddTrailSegment_Metropolis(obj, sample);
                }
            }
            fluxRifleShotUpdateDrawOrDelete_Metropolis(obj);
        }
    }
    return obj;
}
