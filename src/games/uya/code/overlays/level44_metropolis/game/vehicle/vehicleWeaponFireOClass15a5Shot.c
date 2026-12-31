// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB8C8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
extern float D_001DB8C8;
extern float vaFastArcTan_Metropolis(float, float);
extern float vecLength3_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, float *);
extern void matrixTranspose3x3To4x4_Metropolis(float *, float *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern u8 *vehicleWeaponShot15a5Create_Metropolis(u8 *, float *, float *, unsigned int, int, float, float, float, float);
extern int vehicleWeaponNetEventCreateForPlayer_Metropolis(u8 *, int, u8 *, int, float *);

void vehicleWeaponFireOClass15a5Shot_Metropolis(u8 *vehicle, float *target, unsigned int event)
{
    Vector pos, delta, scaled, matrix[4], local;
    u8 *p = *(u8 **)(vehicle + 104);
    u8 *shot, *player;
    float yaw, pitch;

    *(UyaQuadword *)delta = 0;
    if ((*(u8 **)(*(u8 **)(p + 900) + 728))) {
        float *basis = (float *)(vehicle + 192);

        /* Retail evaluates the target angles before replacing them with the lead angles. */
        subtractLoadedOffset(delta, target, (float *)(vehicle + 16));
        yaw = vaFastArcTan_Metropolis(delta[0], delta[1]);
        pitch = -vaFastArcTan_Metropolis(vecLength3_Metropolis(delta), delta[2]);

        *(UyaQuadword *)delta = *(UyaQuadword *)basis;
        vecScale_Metropolis(scaled, (float *)(p + 656), 3.0f);
        addOffset(delta, delta, scaled);
        yaw = vaFastArcTan_Metropolis(delta[0], delta[1]);
        pitch = -vaFastArcTan_Metropolis(vecLength3_Metropolis(delta), delta[2]);
        mobyGetJointWorldPosition_Metropolis(vehicle, p[896], pos);
        matrixTranspose3x3To4x4_Metropolis(matrix[0], basis);
        vecTransformByMatrix4_Metropolis(local, (float *)(p + 656), matrix[0]);

        shot = vehicleWeaponShot15a5Create_Metropolis(vehicle, pos, target, event, 0, yaw, pitch, local[0], D_001DB8C8);

        if (shot) {
            *(int *)(shot + 144) = *(int *)(*(u8 **)(*(u8 **)(p + 900) + 728));
            if (event == 0xffffffffu) {
                player = (*(u8 **)(*(u8 **)(p + 900) + 728));
                if (!player)
                    player = (*(u8 **)(*(u8 **)(p + 900) + 732));
                if (player)
                    *(int *)(*(u8 **)(shot + 104) + 96) = vehicleWeaponNetEventCreateForPlayer_Metropolis(player, 8, shot, 0, target);
                *(short *)(p + 894) = 15;
            }
            p[896] ^= 1;
        }
    }
}
