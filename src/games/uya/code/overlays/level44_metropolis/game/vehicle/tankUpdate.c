// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB4C8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;
typedef struct Player Player;
typedef struct {
    char pad[52];
    void (*enter)(Player *, int, int, int, int);
} Methods;
struct Player {
    char pad[20];
    Methods *methods;
};
typedef struct {
    unsigned int id;
    char pad[172];
    Vector target;
    char skip[328];
    float yaw;
    char gap[36];
    Vector pos, angles, lastPos, lastAngles;
    char reserved[24];
    float rate;
    char extra[68];
    Moby *body;
    int unused;
    Player *pilot;
} Vehicle;
typedef struct { u8 index, active, pad[62]; } Manipulator;
typedef struct {
    float *stats;
    char pad[44];
    float health;
    short maxHealth;
    char gap[8];
    u8 active, unused;
    float scale;
    char skip[30];
    u8 remove;
    char extra[13];
    Manipulator joints[2];
    char space[112];
    Vehicle *vehicle;
    char tail[8];
    int ready;
} Tank;
struct Moby {
    char pad[16];
    Vector pos;
    u8 state, skip[3];
    struct { char pad[70]; u8 type; } *cls;
    char gap[12];
    unsigned short flags;
    char unused[50];
    Tank *tank;
    char tail[36];
    Vehicle *vehicle;
    char space[40];
    u8 mode, extra, bits;
    char rest[49];
    Vector angles;
};
extern u8 D_001A5FB8[];
extern float D_001DB4C8;
extern void tankChildInit_Metropolis(Moby *);
extern void tankDrawCallback_Metropolis(Moby *);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *, int);
extern float effectMotionMeasureGroundClearanceAtPoint_Metropolis(float *, Moby *, float *);
extern unsigned int func_197588(int);
extern void vehicleChildRegisterCallbacks_Metropolis(int, void (*)(Moby *), int, int, int, int, int, int);
extern Vehicle *vehicleChildSpawn_Metropolis(int, Moby *, unsigned int, int, float, int);
extern void mobyAttachManipulator_Metropolis(Moby *, int, Manipulator *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int vaGetLocalPlayerIndexForPlayer_Metropolis(Player *);
extern void vecMoveTowardByMaxStep_Metropolis(float *, float *, float);
extern float springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void tankUpdateManipulators_Metropolis(Moby *);
extern void tankUpdatePilotControlAndWeapon_Metropolis(Moby *);
extern void vehicleChildSpawnDelayedDeathEffect_Metropolis(Vehicle *, Moby *);
extern void vaRegisterDrawFunction_Metropolis(void (*)(Moby *), Moby *);

void tankUpdate_Metropolis(Moby *moby)
{
    Tank *tank = moby->tank;
    Vehicle *v = tank->vehicle;

    if (tank->remove == 1) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    switch (moby->state) {
    case 0: {
        Tank *p = moby->tank;
        unsigned int id = 0xffffffff;
        int i;

        p->stats = &p->health;
        moby->flags |= 0x5020;
        p->active = 1;
        p->health = 40.f;
        p->maxHealth = 40;
        p->scale = D_001DB4C8;
        moby->cls->type = 5;
        moby->bits &= 0xe7;

        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        effectMotionMeasureGroundClearanceAtPoint_Metropolis(moby->pos, moby, moby->pos);
        if (*D_001A5FB8)
            id = func_197588(3);

        vehicleChildRegisterCallbacks_Metropolis(
            3, tankChildInit_Metropolis, 0, 0, 0, 0, 0, 0);
        v = vehicleChildSpawn_Metropolis(3, moby, id, 3600, 2.f, 0);
        p->vehicle = v;
        moby->vehicle = v;

        for (i = 0; i < 2; i++)
            if (!p->joints[i].active)
                mobyAttachManipulator_Metropolis(moby, i, &p->joints[i]);

        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        if (!p->ready)
            moby->mode = 8;
        break;
    }

    case 1:
        if (*D_001A5FB8 && v->id == 0xffffffff)
            v->id = func_197588(3);
        if (v->id != 0xffffffff)
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        break;

    case 2:
    case 5:
        /* State 5 shares the dispatch target and skips pilot entry. */
        if (moby->state == 2) {
            if (vaGetLocalPlayerIndexForPlayer_Metropolis(v->pilot) >= 0)
                mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
            else if (v->pilot) {
                Player *pilot = v->pilot;
                *(UyaQuadword *)v->lastPos = *(UyaQuadword *)moby->pos;
                *(UyaQuadword *)v->lastAngles = *(UyaQuadword *)moby->angles;
                pilot->methods->enter(pilot, 0, 1, 0, 1);
                mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
            }
        }
        break;

    case 3:
        vecMoveTowardByMaxStep_Metropolis(moby->pos, v->target, 0.033333335f);
        springAngleToTarget_Metropolis(
            &moby->angles[2], &v->rate, v->yaw, 0.025f, 0.15f, 0.052359883f, 0);
        if (!v->pilot)
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        *(UyaQuadword *)v->lastPos = *(UyaQuadword *)moby->pos;
        *(UyaQuadword *)v->lastAngles = *(UyaQuadword *)moby->angles;
        break;

    case 4:
        if (v->body->mode != 10) {
            if (!v->pilot)
                mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
            else {
                tankUpdateManipulators_Metropolis(moby);
                tankUpdatePilotControlAndWeapon_Metropolis(moby);
                *(UyaQuadword *)v->pos = *(UyaQuadword *)moby->pos;
                *(UyaQuadword *)v->angles = *(UyaQuadword *)moby->angles;
            }
        }
        break;

    case 6:
    case 7:
        break;
    }

    vehicleChildSpawnDelayedDeathEffect_Metropolis(v, moby);
    vaRegisterDrawFunction_Metropolis(tankDrawCallback_Metropolis, moby);
}
