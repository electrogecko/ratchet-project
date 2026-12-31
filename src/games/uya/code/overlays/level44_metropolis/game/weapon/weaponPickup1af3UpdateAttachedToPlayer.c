// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001DDEF0

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    int pad;
    float origin[3], start[3];
    short duration, time;
} Motion;

typedef struct {
    char pad[4];
    unsigned color;
    int unused;
    float size;
    Vector pos;
    Motion motion;
} Part;

typedef struct {
    char pad[48];
    Part *parts[4];
    short time;
    u8 active, gap[9];
    u8 *player;
} Orbit;

extern u8 *D_001DDEF0;
/* This call site also sets f12, unused in the current probe body. */
extern int probePlayerAnchor(float *, float) __asm__("weaponPickup1af3PlayerAnchorPassesProbe_Metropolis");
extern void weaponPickup1af3RefreshGlobalOrbitVectors_Metropolis(void);
extern void vecScale_Metropolis(float *, float *, float);
extern int weaponPickup1af3UpdateAttachedMotionAndCanEmit_Metropolis(u8 *, u8 *);
extern int randomIntMod_Metropolis(int);
extern void weaponPickup1af3EmitAttachParticles_Metropolis(u8 *, u8 *);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void weaponPickup1af3CleanupOrDelete_Metropolis(u8 *);
extern void vaDeletePart_Metropolis(Part *);
extern float func_00475208(float, float, float, float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern Part *vaPartType3eSpawnFollowOffsetFade_Metropolis(float *, int, int, int);

void weaponPickup1af3UpdateAttachedToPlayer_Metropolis(u8 *obj)
{
    Vector fromDelta, start, goal, toDelta, pos;
    Orbit *p = *(Orbit **)(obj + 104);
    u8 *player = p->player;
    int i;

    if (!player)
        return;
    if (!probePlayerAnchor((float *)(player + 160), 48.f))
        return;
    if (D_001DDEF0 == obj)
        weaponPickup1af3RefreshGlobalOrbitVectors_Metropolis();

    if (p->active) {
        register u8 *first __asm__("$4");
        float *out = (float *)(obj + 16);

        vecScale_Metropolis(out, (float *)(player + 592), -.75f);
        {
            UyaQuadword center = loadVector((float *)(player + 160));
            UyaQuadword offset = loadVector(out);
            __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(center) : "j"(offset));
            storeVector(out, center);
        }

        *(float *)(obj + 252) = .52359879f;
        first = obj;
        __asm__ ("" : : "m"(*(float *)(obj + 252)));
        if (weaponPickup1af3UpdateAttachedMotionAndCanEmit_Metropolis(first, player) &&
            !randomIntMod_Metropolis(5))
            weaponPickup1af3EmitAttachParticles_Metropolis(obj, player);
    }

    if (vaFastDecTimeShort_Metropolis(&p->time)) {
        weaponPickup1af3CleanupOrDelete_Metropolis(obj);
        return;
    }

    vecScale_Metropolis(goal, (float *)(player + 592), -.75f);
    storeLoadedSumXYZ(goal, (float *)(player + 160), goal);

    for (i = 0; i < 4; i++) {
        Part *part = p->parts[i];
        if (part) {
            Motion *motion = &part->motion;
            if (vaFastDecTimeShort_Metropolis(&motion->time)) {
                if (!p->active && D_001DDEF0)
                    p->active = 1;
                vaDeletePart_Metropolis(part);
                p->parts[i] = 0;
            } else {
                float t = 1.f - (float)motion->time / motion->duration;
                Part *spark;
                float *src = motion->start;

                start[0] = src[0];
                start[1] = src[1];
                start[2] = src[2];
                start[3] = 0.f;

                fromDelta[0] = start[0] - motion->origin[0];
                fromDelta[1] = start[1] - motion->origin[1];
                fromDelta[2] = start[2] - motion->origin[2];

                toDelta[0] = goal[0] - motion->origin[0];
                toDelta[1] = goal[1] - motion->origin[1];
                toDelta[2] = goal[2] - motion->origin[2];

                part->pos[0] = func_00475208(fromDelta[0], start[0], goal[0], toDelta[0], t);
                part->pos[1] = func_00475208(fromDelta[1], start[1], goal[1], toDelta[1], t);
                part->pos[2] = func_00475208(fromDelta[2], start[2], goal[2], toDelta[2], t);

                pos[0] = randomSignedFloatRange_Metropolis(0.f, .01f) + part->pos[0];
                pos[1] = randomSignedFloatRange_Metropolis(0.f, .01f) + part->pos[1];
                pos[2] = randomSignedFloatRange_Metropolis(0.f, .01f) + part->pos[2];
                spark = vaPartType3eSpawnFollowOffsetFade_Metropolis(pos, 20, 0, 0);
                if (spark) {
                    spark->color = 0x7f7f4040;
                    spark->size = 10000.f;
                }
            }
        }
    }
}
