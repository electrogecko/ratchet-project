// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *D_2494A0[8];
extern int playerIsActiveOrRecentlyUpdated_Metropolis(u8 *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int gatlingTurretTargetLineBlocked_Metropolis(float *, float *, u8 *);

u8 *gatlingTurretFindClosestPlayerTarget_Metropolis(u8 *turret, u8 *p, float *start)
{
    float end[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float radius = *(float *)(p + 596);
    float best = radius * radius;
    u8 *result = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (D_2494A0[i] && *(int *)(D_2494A0[i] + 9544) != *(int *)(p + 636) &&
            playerIsActiveOrRecentlyUpdated_Metropolis(D_2494A0[i])) {
            u8 *player = D_2494A0[i];
            u8 *target = *(u8 **)(player + 9508);
            u8 *vehicle = *(u8 **)(player + 9512);
            float dist;
            int blocked;

            if (vehicle)
                target = *(u8 **)(vehicle + 720);

            end[0] = *(float *)target / 1024.f;
            end[1] = *(float *)(target + 4) / 1024.f;
            end[2] = *(float *)(target + 8) / 1024.f;
            end[3] = 0;
            dist = vecDistanceSquared_Metropolis(start, end);
            if (dist < best) {
                *(int *)(turret + 152) = 0;
                *(UyaQuadword *)origin = *(UyaQuadword *)start;
                blocked = gatlingTurretTargetLineBlocked_Metropolis(origin, end, target);
                *(int *)(turret + 152) = *(int *)(*(u8 **)(turret + 36) + 16);

                if (!blocked) {
                    best = dist;
                    result = target;
                }
            }
        }
    }
    return result;
}
