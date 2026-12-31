// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[152];
    int active;
} Target;

typedef struct {
    char pad[9508];
    void *ignored;
    char gap[28];
    int index, team;
} Player;

typedef struct {
    char pad[80];
    Player *player;
} State;

typedef struct {
    char pad[104];
    State *state;
} Weapon;

typedef struct {
    char pad[24];
    Target *target;
    int unused;
    Vector point;
} Hit;

typedef struct {
    char pad[33];
    signed char upgrade;
    char skip[14];
    float damage;
    char tail[76];
} Config;

extern Config D_003BA090[];
extern Hit D_0025BA00;
extern Vector D_0025BA20;

/* The collision point starts 32 bytes into the hit record. */
#define IMPACT ((Hit *)((unsigned int)D_0025BA20 - 32))

extern Player *D_002494A0[];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern void gravityBombOClass1093Create_Metropolis(float *, float *, float *, int, Weapon *, Player *);
extern int playerHasWeaponUpgradeBit_Metropolis(Player *, int);
extern float vecDistance_Metropolis(float *, float *);
extern void blitzCannonBuildTargetGuideMetrics_Metropolis(Target *, float *, float *);
extern void func_00476590(Target *, float *);

Target *blitzCannonBuildAimVector_Metropolis(Weapon *source, float *start, float *end, float *out, float spread)
{
    register Weapon *weapon __asm__("$21") = source;
    float angle = spread;
    Vector direction;
    float near, far;
    register Player *player __asm__("$20") = weapon->state->player;
    Player *owner;
    void *ignored;
    int hit;

    if (!player) {
        /* Keep the missing-player return distinct from the miss path. */
        __asm__ volatile ("");
        return 0;
    }

    storeLoadedDifferenceXYZ(out, end, start);
    vecNormalizeToLength_Metropolis(out, out, 1.5f);
    out[3] = 5627.925f;

    {
        int index = player->index;
        ignored = player->ignored;
        owner = D_002494A0[index];
        __asm__ ("" : : "r"(owner), "r"(ignored), "r"(index));
    }
    mode8RestoreTeamMobyTargets_Metropolis(owner ? owner->team : -1);
    hit = vaCollLineFix_Metropolis(start, end, 16, ignored, 0);
    mode8ClearTeamMobyTargets_Metropolis();

    if (hit) {
        storeLoadedDifferenceXYZ(direction, end, start);
        vecNormalizeToLength_Metropolis(direction, direction, 1.f);
        {
            UyaQuadword contact;
            UyaQuadword ref;
            /* Address the full contact vector through its first word for lqc2. */
            __asm__ ("lqc2 %0,%1" : "=j"(contact) : "m"(D_0025BA20[0]));
            ref = loadVector(start);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(contact) : "j"(ref));
            storeVector(direction, contact);
        }
        gravityBombOClass1093Create_Metropolis(start, direction, D_0025BA20, 1, weapon, player);

        if (IMPACT->target && IMPACT->target->active) {
            Config *cfg;
            float damage, dist, limit, result;
            float scale, factor;

            if (playerHasWeaponUpgradeBit_Metropolis(player, 2))
                cfg = &D_003BA090[D_003BA090[2].upgrade];
            else {
                Config *base = D_003BA090;
                __asm__ ("" : "+r"(base));
                cfg = base + 2;
            }

            damage = cfg->damage;
            dist = vecDistance_Metropolis(D_0025BA20, start);
            scale = angle - 0.08726646f;
            if (scale < 0)
                scale = 0;
            factor = (scale / 0.23998277f) * 0.5f;
            factor = 1.f - factor;

            limit = 33.f;
            blitzCannonBuildTargetGuideMetrics_Metropolis(IMPACT->target, &near, &far);
            if (far < 10.f)
                limit = 11.5f;
            if (dist < near)
                result = (damage + damage) * factor;
            else if (dist < far)
                result = damage * factor;
            else if (dist < limit)
                result = damage * 0.6f;
            else
                result = damage * 0.3f;
            out[7] = result;
            __asm__ ("" : : "m"(out[7]));
            func_00476590(D_0025BA00.target, out);
        }
        {
            register Hit *hitInfo __asm__("$2") = &D_0025BA00;
            return hitInfo->target;
        }
    }

    storeLoadedDifferenceXYZ(direction, end, start);
    gravityBombOClass1093Create_Metropolis(start, direction, end, 0, weapon, player);
    return 0;
}
