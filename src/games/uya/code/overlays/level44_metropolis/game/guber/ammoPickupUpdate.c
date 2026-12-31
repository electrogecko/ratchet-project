// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB244

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    int padding[4];
    int type, delay, timer, unused;
    int values[4];
} Pickup;
typedef struct {
    char pad[36];
    float scale;
} Class;
typedef struct {
    char pad[16];
    Vector pos;
    unsigned char state, gap[3];
    Class *cls;
    int unused;
    float scale;
    unsigned char alpha, draw;
    short distance;
    unsigned short flags;
    char pad1[50];
    Pickup *data;
    char pad2[42];
    unsigned short timer;
    char pad3[18];
    short oClass;
    char pad4[20];
    Vector basis[3], rotation;
} Moby;
typedef struct {
    char pad[160];
    Vector pos;
} Player;
typedef struct {
    char pad[24];
    int entity, unused;
    Vector point;
} Hit;
extern Hit D_0025BA00;
extern int *D_002412A0;
extern float D_001DB244;
extern int ammoPickupIsEnabledForMatchMode_Metropolis(Moby *);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern int *ammoPickupFindConfigByOClass_Metropolis(int);
extern void guberMobyEnsureStatic_Metropolis(Moby *, int, int);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int mobyConsumeStateEntryLatch_Metropolis(Moby *);
extern float angleAddWrapPi_Metropolis(float, float);
extern void quatSineHalfAngle_Metropolis(float *, float *, float);
extern void vecRotateByQuatVector_Metropolis(float *, float *, float *);
extern void matrixExtractEulerLikeRotation_Metropolis(float *, float *);
extern void ammoPickupEmitDrawParticles_Metropolis(Moby *);
extern Player *vaGetMissionDef_Metropolis(int);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int ammoPickupCanBeCollectedByPlayer_Metropolis(Player *, Moby *);

void ammoPickupUpdate_Metropolis(Moby *moby)
{
    Vector start, end;
    Pickup *p = moby->data;
    int i;

    switch (moby->state) {
    case 0: {
        int *config;

        if (!ammoPickupIsEnabledForMatchMode_Metropolis(moby)) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }

        vecNormalizeToLength_Metropolis(start, moby->basis[2], 0.5f);
        storeLoadedSumXYZ(start, start, moby->pos);
        vecNormalizeToLength_Metropolis(end, moby->basis[2], -20.f);
        addLoadedOffset(end, end, moby->pos);
        if (vaCollLineFix_Metropolis(start, end, 2, 0, 0) && !D_0025BA00.entity) {
            vecNormalizeToLength_Metropolis(moby->pos, moby->basis[2], 0.75f);
            addLoadedOffset(moby->pos, moby->pos, D_0025BA00.point);
        }

        moby->scale = moby->cls->scale * 1.5f;
        p->timer = 0;
        p->delay *= 1000;
        config = ammoPickupFindConfigByOClass_Metropolis(moby->oClass);
        p->type = config[1];
        p->values[0] = config[2];
        p->values[1] = config[3];
        p->values[2] = config[4];
        p->values[3] = config[5];
        guberMobyEnsureStatic_Metropolis(moby, -1, 1);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        break;
    }

    case 1:
        if (mobyConsumeStateEntryLatch_Metropolis(moby))
            moby->flags &= ~0x41;

        if (moby->rotation[0] == 0 && moby->rotation[1] == 0) {
            moby->rotation[2] = angleAddWrapPi_Metropolis(moby->rotation[2], 0.07853982f);
        } else {
            /* Reuse the ground probe scratch vector for the quaternion. */
            quatSineHalfAngle_Metropolis(start, moby->basis[2], 0.07853982f);
            vecRotateByQuatVector_Metropolis(moby->basis[0], moby->basis[0], start);
            vecRotateByQuatVector_Metropolis(moby->basis[1], moby->basis[1], start);
            matrixExtractEulerLikeRotation_Metropolis(moby->basis[0], moby->rotation);
        }
        if (moby->draw)
            ammoPickupEmitDrawParticles_Metropolis(moby);

        for (i = 0; ; i++) {
            Player *player;

            if (i >= *D_002412A0)
                return;
            player = vaGetMissionDef_Metropolis(i);
            if (player &&
                vecDistanceSquared_Metropolis(player->pos, moby->pos) < D_001DB244 &&
                ammoPickupCanBeCollectedByPlayer_Metropolis(player, moby)) {
                moby->flags |= 0x41;
                mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
                break;
            }
        }
        break;

    case 2:
        if (++moby->timer > 90) {
            moby->flags &= ~0x41;
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        }
        break;

    case 3:
        if (mobyConsumeStateEntryLatch_Metropolis(moby))
            moby->flags |= 0x41;
        break;
    }
}
