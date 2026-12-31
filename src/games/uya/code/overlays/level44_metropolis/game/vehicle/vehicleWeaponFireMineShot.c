// shelf-compile-profile: g8_opt_stack_vu0_fpu2_minevelocity_ps2eeas
// shelf-hoist-only: D_001DB8BC

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x2e0
    /* 0x000 */ u8 pad[732];
    /* 0x2dc */ u8 *player;
} Driver;

typedef struct { // 0x3bc
    /* 0x000 */ u8 pad[897];
    /* 0x381 */ u8 barrel;
    /* 0x382 */ u8 gap[2];
    /* 0x384 */ Driver *driver;
    /* 0x388 */ u8 gap2[48];
    /* 0x3b8 */ int cooldown;
} Weapon;

typedef struct { // 0x78
    /* 0x00 */ u8 pad[116];
    /* 0x74 */ int event;
} Mine;

extern float D_001DB8BC;
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, float *);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern u8 *mineShotCreateFromVehicleWeapon_Metropolis(int, u8 *, UyaQuadword *, UyaQuadword *, int, int);
extern int vehicleWeaponNetEventCreateForPlayer_Metropolis(u8 *, int, u8 *, int, float *);

void vehicleWeaponFireMineShot_Metropolis(u8 *vehicle, float *target, unsigned int event)
{
    Vector pos, velocity;
    Weapon *p = *(Weapon **)(vehicle + 104);
    u8 *shot, *player;
    register float time __asm__("$f20");
    register float length __asm__("$f0");
    register float speed __asm__("$f12");
    register float height __asm__("$f0");

    if (p->driver->player) {
        mobyGetJointWorldPosition_Metropolis(vehicle, p->barrel + 13, pos);

        /* Separate the vertical drop from the horizontal shot direction. */
        height = pos[2] - target[2];
        {
            UyaQuadword offset = loadVector(pos);
            UyaQuadword delta = loadVector(target);

            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(offset));
            storeVector(velocity, delta);
        }
        velocity[2] = 0.0f;

        time = height + height;
        __asm__ ("" : "+f"(time));
        time /= D_001DB8BC;
        __asm__ volatile ("sqrt.s %0,%1" : "=f"(time) : "f"(time));

        length = vecLength_Metropolis(velocity);
        speed = length / time;
        if (length > 0.0f)
            vecScale_Metropolis(velocity, velocity, speed / length);
        else
            clearQuadword(velocity);

        shot = mineShotCreateFromVehicleWeapon_Metropolis((int)vehicle, p->driver->player,
                (UyaQuadword *)pos, (UyaQuadword *)velocity, 1, event);
        if (shot) {
            /* A local shot also starts the cooldown. */
            if (event == 0xffffffffu) {
                player = p->driver->player;
                if (player)
                    (*(Mine **)(shot + 104))->event =
                            vehicleWeaponNetEventCreateForPlayer_Metropolis(player, 9, shot, 0, target);
                p->cooldown = 45;
            }
            p->barrel ^= 1;
        }
    }
}
