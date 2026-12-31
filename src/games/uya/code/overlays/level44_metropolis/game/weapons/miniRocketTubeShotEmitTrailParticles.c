// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[9540];
    int id, team;
} Player;

typedef struct {
    char pad[84];
    int speed;
    Player *player;
} Shot;

typedef struct {
    char pad[16];
    Vector pos;
    char gap[72];
    Shot *shot;
} Moby;

typedef struct {
    char pad[52];
    float power;
    char gap[72];
} Profile;

extern Profile D_003BA090[];
extern Player *D_002494A0[8];
extern void *D_0025FA80[];
extern void vecScale_Metropolis(float *, const float *, float);
extern int playerHasWeaponUpgradeBit_Metropolis(Player *, int);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollMobysSphereFix_Metropolis(float *, int, Moby *, int, float);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern void effectEmitTowardMobyTargetList_Metropolis(void *, const float *, void *const *, int, void *, int,
    unsigned char, unsigned char, int, float, float, float);

void miniRocketTubeShotEmitTrailParticles_Metropolis(Moby *moby, const float *direction, void *skip, int flag)
{
    Vector temp, pos;
    Shot *shot = moby->shot;
    register Profile *profile __asm__("$5");
    Player *player;
    float power;
    int count;
    register int team __asm__("$2");
    float *origin;

    vecScale_Metropolis(temp, direction, -3.0f);
    if (playerHasWeaponUpgradeBit_Metropolis(shot->player, 4)) {
        register Profile *base __asm__("$3") = D_003BA090;
        __asm__ ("" : "+r"(base));
        {
            register int n __asm__("$2") = ((signed char *)base)[545];
            profile = (Profile *)(n * sizeof(Profile) + (int)base);
        }
    } else {
        register Profile *base __asm__("$2") = D_003BA090;
        __asm__ ("" : "+r"(base));
        profile = &base[4];
    }

    power = profile->power;
    {
        register Player *owner __asm__("$2") = shot->player;
        register int id __asm__("$2") = owner->id;
        register int offset __asm__("$3") = id * sizeof(Player *);

        player = *(Player **)(offset + (int)D_002494A0);
    }

    origin = moby->pos;
    team = player ? player->team : -1;
    mode8RestoreTeamMobyTargets_Metropolis(team);
    {
        register Moby *source __asm__("$6") = moby;
        float radius = 4.0f;
        __asm__ ("" : "+r"(source) : "f"(radius));
        count = vaCollMobysSphereFix_Metropolis(origin, 16, source, 0, radius);
    }
    mode8ClearTeamMobyTargets_Metropolis();

    {
        /* Retail loads the position before forming both effect words. */
        UyaQuadword copy = *(UyaQuadword *)moby->pos;
        __asm__ volatile ("" : "+r"(copy));
        {
            int word = 0x1010001;
            int alt = 0x1010000;

            __asm__ volatile ("" : "+r"(copy) : "r"(word), "r"(alt));
            *(UyaQuadword *)pos = copy;
            effectEmitTowardMobyTargetList_Metropolis(moby, pos, D_0025FA80, count,
                skip, flag ? alt : word, 3, 1, -1, power, (float)shot->speed, 1.0f);
        }
    }
}
