// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { char pad[452]; int buttons; } Pad;
typedef struct { char pad[3168]; int fixed, target; } Radar;
typedef struct {
    char pad[9417];
    unsigned char slot;
    char gap[106];
    Pad *padInput;
    char pad2[16];
    int team;
    char pad3[12];
    Radar *radar;
} Player;
typedef struct {
    char pad[64];
    int defaults[8], targets[8];
    char gap[40];
    int teams[8];
} Objectives;
typedef struct { char pad[524]; Objectives *list; } Stats;
typedef struct { char data[256]; } Moby;

extern int D_00248A80[4];
extern Moby *D_002485DC;
extern Stats D_0034F2E0;
extern void uiRadarResolveTrackedObjectivePosition_Metropolis(Player *, float *, float *);
extern int uiRadarObjectiveSlotFilterReturnFalse_Metropolis(int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void uiRadarProjectMobyPosition_Metropolis(Moby *, float *, float *);
extern float vecDot3_Metropolis(float *, float *);
extern float vaFastArcSin_Metropolis(float);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(Player *);

static inline float weight(float dot, float *from, float *to)
{
    float angle = 1.57079637f - vaFastArcSin_Metropolis(dot);
    float dist;

    /* Keep the absolute angle before the distance call and its scale after it. */
    __asm__ ("abs.s %0,%1" : "=f"(angle) : "f"(angle) : "memory");
    dist = vecDistanceSquared_Metropolis(from, to) * 100.f;
    __asm__ ("" : "+f"(angle));
    angle *= 100.f;
    return dist + dist * angle;
}

void uiRadarUpdatePlayerTargetSelection_Metropolis(Player *player)
{
    Vector input, origin, point, dir;
    float *from;
    register int active __asm__("$22");
    int best, i;
    register int fallback __asm__("$23");
    float cost;

    clearQuadword(input);
    if (player->padInput->buttons & 0x4000)
        input[1] = 1.f;
    else if (player->padInput->buttons & 0x1000)
        input[1] = -1.f;
    if (player->padInput->buttons & 0x8000)
        input[0] = -1.f;
    else if (player->padInput->buttons & 0x2000)
        input[0] = 1.f;

    active = 0;
    if (input[0] != 0.f || input[1] != 0.f)
        active = 1;

    clearQuadword(origin);
    uiRadarResolveTrackedObjectivePosition_Metropolis(player, origin, origin + 1);
    /* Retain the origin pointer across the candidate loop. */
    from = origin;
    __asm__ ("" : "+r"(from));

    if (active) {
        D_00248A80[player->slot] = 12;
    }
    if (!active) {
        if (!uiRadarObjectiveSlotFilterReturnFalse_Metropolis(player->radar->target))
            return;
    } else {
        vecNormalizeToLength_Metropolis(input, input, 1.f);
    }

    best = -1;
    fallback = -1;
    cost = 100000.f;
    for (i = 0; i < 8; i++) {
        int id;
        Moby *obj;
        float dot, score;

        if (i == player->radar->target)
            continue;
        id = D_0034F2E0.list->targets[i];
        if (id < 0 || D_0034F2E0.list->teams[i] != player->team)
            continue;
        obj = &D_002485DC[id];
        if (uiRadarObjectiveSlotFilterReturnFalse_Metropolis(i))
            continue;

        clearQuadword(point);
        uiRadarProjectMobyPosition_Metropolis(obj, point, point + 1);
        storeLoadedDifferenceXYZ(dir, point, origin);
        vecNormalizeToLength_Metropolis(dir, dir, 1.f);
        dot = vecDot3_Metropolis(input, dir);
        if (dot > 0.f || !active) {
            score = weight(dot, from, point);
            if (best == -1 || score < cost) {
                cost = score;
                best = i;
            }
        }
    }

    if (player->radar->fixed == -1) {
        float dot, score;

        i = uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(player);
        {
            Moby *obj = &D_002485DC[D_0034F2E0.list->defaults[i]];

            clearQuadword(point);
            uiRadarProjectMobyPosition_Metropolis(obj, point, point + 1);
        }
        storeLoadedDifferenceXYZ(dir, point, origin);
        vecNormalizeToLength_Metropolis(dir, dir, 1.f);
        dot = vecDot3_Metropolis(input, dir);
        if (dot > 0.f) {
            score = weight(dot, from, point);
            if (best == -1 || score < cost) {
                fallback = i;
                best = -1;
            }
        }
    }

    if (uiRadarObjectiveSlotFilterReturnFalse_Metropolis(player->radar->target)) {
        player->radar->target = -1;
        player->radar->fixed = fallback;
    }
    if (best != -1) {
        player->radar->target = best;
        player->radar->fixed = -1;
    } else if (fallback != -1) {
        player->radar->target = -1;
        player->radar->fixed = fallback;
    }
}
