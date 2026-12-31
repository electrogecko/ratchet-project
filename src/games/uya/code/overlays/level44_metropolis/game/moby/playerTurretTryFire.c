/* The per-file profile uses two FPU idle slots before each division and
 * the overlay GP alias for the delay-slot session load. */

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { u8 pad[416]; int buttons; } Input;

typedef struct {
    int id;
    u8 pad[796];
    short cooldown;
    u8 pad2[8722];
    Input *input;
    u8 pad3[16];
    int team;
} Player;

typedef struct { u8 pad[728]; Player *player; } Seat;

typedef struct {
    u8 pad[472];
    int joint, delay;
    u8 pad2[24];
    Seat *seat;
    int pad3;
    Vector forward;
    u8 pad4[124];
    int handle;
    u8 pad5[16];
    Vector direction;
    float blend;
    u8 pad6[92];
    Vector target;
} Turret;

typedef struct {
    u8 pad[104];
    void *data;
    u8 pad2[36];
    int owner;
} Moby;

extern struct { u8 pad[384]; int mode; } *D_002417C0;
extern float D_001DB320;
extern int vaFastDecTimeInt_Metropolis(int *);
extern void mobyBuildJointWorldMatrix_Metropolis(Moby *, int, Vector *);
extern float vecDistance_Metropolis(float *, float *);
extern void effectHandleBuildOffsetEndpoint_Metropolis(int, float *, int);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern Moby *effectOClass0ea7Create_Metropolis(Moby *, float *, float *, int, unsigned, int, int, float);
extern void playerPlaySound_Metropolis(int, Input *);
extern int vehicleWeaponNetEventCreateForPlayer_Metropolis(Player *, int, Moby *, int, float *);

void playerTurretTryFire_Metropolis(Moby *obj)
{
    Turret *p = obj->data;
    Player *player = p->seat->player;
    Vector matrix[4], direction, target, offset;
    register float blend __asm__("$f20");
    float length;
    Moby *shot;

    vaFastDecTimeInt_Metropolis(&p->delay);
    if (p->delay > 0 || player->cooldown > 0 || !(player->input->buttons & 0xa8))
        return;

    mobyBuildJointWorldMatrix_Metropolis(obj, p->joint, matrix);
    blend = p->blend;
    __asm__ volatile ("" : "+f"(blend) : : "memory");
    if (blend >= 0.9f) {
        blend -= 0.9f;
        __asm__ ("" : "+f"(blend));
        blend = blend / (1.0f - 0.9f);
        length = vecDistance_Metropolis(matrix[3], p->target) / 1.25000012f;
        effectHandleBuildOffsetEndpoint_Metropolis(p->handle, target, 0);
        vecScale_Metropolis(offset, p->direction, length * blend);
        storeSumXYZ(target, target, offset);
    } else {
        *(UyaQuadword *)target = *(UyaQuadword *)p->target;
    }

    {
        register UyaQuadword diff __asm__("vf2") = loadVector(target);
        register UyaQuadword origin __asm__("vf1") = loadVector(matrix[3]);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(diff) : "j"(origin));
        storeVector(direction, diff);
    }
    if (vecDot3_Metropolis(direction, matrix[0]) > 0.0f)
        vecNormalizeToLength_Metropolis(direction, direction, 1.25000012f);
    else
        vecNormalizeToLength_Metropolis(direction, p->forward, 1.25000012f);

    {
        int team = player->team;

        if (D_002417C0->mode == 2)
            team = 0;
        shot = effectOClass0ea7Create_Metropolis(obj, direction, matrix[3], 0,
                                                 0xffffffffU, 1, team, D_001DB320);
    }

    playerPlaySound_Metropolis(27, player->input);
    if (shot) {
        int event, kind = 11;
        shot->owner = player->id;
        if (!p->joint)
            kind = 10;
        event = vehicleWeaponNetEventCreateForPlayer_Metropolis(player, kind, shot, 0, direction);
        ((int *)shot->data)[12] = event;
    }

    p->delay = 8;
    p->joint = (p->joint + 1) & 1;
}
