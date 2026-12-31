// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[4228];
    float yaw, pitch;
    char gap[4884];
    Vector pos;
    float unused, elevation, heading;
    char extra[360];
    void *moby;
} Player;

extern Vector D_0025BA20;
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);
extern void playerBuildMovementSpaceVector_Metropolis(Player *, float *, float, float, float, int);
extern float vaFastArcTan_Metropolis(float, float);
extern float vecLength3_Metropolis(float *);

int playerTryUpdateAimAnglesFromCollision_Metropolis(Player *player)
{
    Vector end, origin, delta;

    vecFromSphericalAngles_Metropolis(end, 10.f, player->heading, -player->elevation);
    storeLoadedSumXYZ(end, end, player->pos);
    if (vaCollLineFix_Metropolis(player->pos, end, 4, player->moby, 0)) {
        playerBuildMovementSpaceVector_Metropolis(player, origin, 0.5f, 0.f, 0.5f, 1);
        {
            UyaQuadword hit;
            UyaQuadword ref = loadVector(origin);
            /* Address the full contact vector through its first word for lqc2. */
            __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(D_0025BA20[0]));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(hit) : "j"(ref));
            storeVector(delta, hit);
        }

        player->yaw = vaFastArcTan_Metropolis(delta[0], delta[1]);
        player->pitch = vaFastArcTan_Metropolis(vecLength3_Metropolis(delta), delta[2]);
        return 1;
    }
    return 0;
}
