// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad, position;
} Target;

typedef struct {
    Vector pad[2], forward, pad1[7], position;
    float gap[2], yaw;
    char pad2[3844];
    Vector thrust;
    float thrustYaw;
    char pad3[108];
    Vector direction;
    char pad4[20];
    Target *target;
    int locked;
    float angle;
    char pad5[8];
    Target *saved;
    char pad6[2456];
    unsigned char fresh;
    char pad7[2643];
    float strength;
} Player;

extern void playerRefreshIdealThrustFromPad_Metropolis(Player *, float, int);
extern Target *playerFindBestStateObjectAssistTarget_Metropolis(Player *, float, float, float, float, float *, int, int);
extern float vaFastArcTan_Metropolis(float, float);
extern void playerSetMovementSpaceZ_Metropolis(Player *, float *, float *, float);

void playerUpdateStateObjectAssistTarget_Metropolis(Player *player, float range, float a, float b)
{
    Vector direction;
    Target *target;
    float yaw;

    if (player->locked)
        return;

    *(UyaQuadword *)direction = *(UyaQuadword *)player->forward;
    yaw = player->yaw;
    if (player->strength > 0.5f) {
        playerRefreshIdealThrustFromPad_Metropolis(player, 1.0f, 0);
        *(UyaQuadword *)direction = *(UyaQuadword *)player->thrust;
        yaw = player->thrustYaw;
        player->locked = 1;
        player->target = 0;
    }

    if (player->fresh || !player->saved)
        target = playerFindBestStateObjectAssistTarget_Metropolis(player, range, yaw, a, b, direction, -1, 0);
    else
        target = player->saved;

    if (target && (!player->target || player->locked)) {
        player->angle = vaFastArcTan_Metropolis(
            target->position[0] - player->position[0], target->position[1] - player->position[1]);
        {
            UyaQuadword dst, src;
            __asm__ volatile("lqc2 %0,%1" : "=j"(dst) : "m"(*(UyaQuadword *)target->position));
            __asm__ volatile("lqc2 %0,%1" : "=j"(src) : "m"(*(UyaQuadword *)player->position));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(dst) : "j"(src));
            storeVector(player->direction, dst);
        }
        /* Finish the direction store before publishing the target. */
        __asm__ volatile("" : : : "memory");
        player->target = target;
        if (player->fresh)
            player->saved = target;
    } else {
        player->angle = yaw;
        *(UyaQuadword *)player->direction = *(UyaQuadword *)direction;
    }

    playerSetMovementSpaceZ_Metropolis(player, player->direction, player->direction, 0.0f);
}
