// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DBE64

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[248];
    float yaw;
} Body;

typedef struct {
    char pad[720];
    Body *body;
    char gap[40];
    short type;
} Vehicle;

typedef struct {
    char pad[320];
    Vector forward;
    char gap[9172];
    Body *body;
    Vehicle *vehicle;
} Player;

typedef struct {
    char pad[8];
    Player *player;
    char gap[100];
    int mode;
    char extra[12];
    Vector point;
    char rest[180];
    void *params;
} Group;

typedef struct {
    char pad[832];
    Vector base;
    char gap[80];
    Vector aim;
} Actor;

typedef struct {
    char pad[104];
    void *state;
} Moby;

extern float *D_001DBE64;
extern char D_002476C8[], D_002476E0[];
extern float vecDistance3_Metropolis(const float *, const float *);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float vecDot3_Metropolis(const float *, const float *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);

void effect109dGroupAim109dAtPlayerOrVehicle_Metropolis(Moby *moby, Moby *controller)
{
    Group *g = controller->state;
    Actor *actor = moby->state;
    Vector dir;
    float distance = vecDistance3_Metropolis(g->point, actor->aim);

    if (g->mode == 1 && distance < 15.0f &&
        (!g->player->vehicle || g->player->vehicle->type != 2))
        return;

    if (!g->player->vehicle || g->player->vehicle->type != 2) {
        dir[0] = vaFastCosf_Metropolis(g->player->body->yaw) * *D_001DBE64;
        {
            float sine = vaFastSinf_Metropolis(g->player->body->yaw);
            float scale = *D_001DBE64;
            dir[2] = 0;
            dir[1] = sine * scale;
        }
    } else {
        dir[0] = vaFastCosf_Metropolis(g->player->vehicle->body->yaw) * *D_001DBE64;
        {
            float sine = vaFastSinf_Metropolis(g->player->vehicle->body->yaw);
            float scale = *D_001DBE64;
            dir[2] = 0;
            dir[1] = sine * scale;
        }
    }

    if (vecDot3_Metropolis(dir, g->player->forward) >= 0.0f)
        g->params = D_002476C8;
    else
        g->params = D_002476E0;

    dir[0] = -dir[0];
    dir[1] = -dir[1];
    vecNormalizeToLength_Metropolis(dir, dir, *D_001DBE64);
    storeLoadedSumXYZ(actor->aim, dir, actor->base);
}
