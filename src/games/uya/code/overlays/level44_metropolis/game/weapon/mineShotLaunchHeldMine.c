// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001DB5E8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector motion;
    Vector pad;
    Vector offset;
    int unused;
    short life, sign;
    u8 spare[68];
    short owner;
} Mine;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, pad1[11];
    float scale;
    u8 pad2[56];
    Mine *mine;
} Moby;

typedef struct {
    u8 pad[320];
    Vector motion;
    u8 pad2[380];
    Moby *linked;
    u8 pad3[8];
    short facing;
    u8 pad4[8778];
    Moby *obj;
} Player;

extern Player *D_002494A0[];
extern int D_001DB5E8;
extern Vector D_0025BA20[];
extern float randomFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void *mobyGetLinkedTransformState_Metropolis(Moby *);
extern void guiResolvePlayerRelativeVector_Metropolis(Player *, float *, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

void mineShotLaunchHeldMine_Metropolis(float *pos, Moby *obj, float *velocity)
{
    Mine *mine = obj->mine;
    Player *player = 0;
    Vector drift, from, normal;

    if (mine->owner >= 0 && mine->owner < 8) {
        /* Keep the signed slot in the high half until converting it to a byte offset. */
        int high = mine->owner << 16;

        __asm__ ("" : "+r"(high));
        player = *(Player **)((high >> 14) + (unsigned)D_002494A0);
    }
    if (player) {
        *(UyaQuadword *)from = 0;
        from[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        from[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        from[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        *(UyaQuadword *)drift = *(UyaQuadword *)from;

        obj->state = 1;
        obj->scale /= 0.65f;
        vecNormalizeToLength_Metropolis(drift, drift,
                                        randomFloatRange_Metropolis(0.000166666665f, 0.00166666682f));
        storeLoadedSumXYZ(mine->motion, drift, velocity);
        if (player->linked && mobyGetLinkedTransformState_Metropolis(player->linked))
            storeSumXYZ(mine->motion, mine->motion, player->motion);

        mine->life = 120;
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)pos;
        mine->sign = player && player->facing ? -1 : 1;
        guiResolvePlayerRelativeVector_Metropolis(player, obj->pos, mine->offset);
        vecNormalizeToLength_Metropolis(mine->offset, mine->offset, 0.00327777793f);

        /* Start the line test at the owner position, at launch height. */
        *(UyaQuadword *)from = *(UyaQuadword *)player->obj->pos;
        from[2] = pos[2];
        if (vaCollLineFix_Metropolis(from, pos, D_001DB5E8, player->obj, 0)) {
            *(UyaQuadword *)obj->pos = *(UyaQuadword *)D_0025BA20[0];
            vecNormalizeToLength_Metropolis(normal, D_0025BA20[2], 0.0026944445f);
            storeLoadedSumXYZ(obj->pos, obj->pos, normal);
            vecReflectAcrossNormalIfIncoming_Metropolis(mine->motion, mine->motion, D_0025BA20[2]);
            vecScale_Metropolis(mine->motion, mine->motion, 0.6f);
        }
    }
}
