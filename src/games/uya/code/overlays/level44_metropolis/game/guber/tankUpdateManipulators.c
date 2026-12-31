// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8
// shelf-hoist-only: D_001DB530 D_001DB534 D_001DB540 D_001DB538 D_001DB53C

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[256];
    float x, y;
    char gap[156];
    int buttons;
} Input;

typedef struct {
    char pad[9524];
    Input *input;
} Player;

typedef struct {
    char pad[728];
    Player *player;
} Vehicle;

typedef struct {
    char pad[128];
    Vector yawQuat;
    char gap[48];
    Vector pitchQuat;
    char rest[80];
    Vector hit, normal;
    char extra[16];
    float yaw, pitch;
    char reserved[8];
    Vehicle *vehicle;
    int result, timer;
} Tank;

typedef struct {
    char pad[104];
    Tank *tank;
} Moby;

extern float D_001DB530, D_001DB534, D_001DB540, D_001DB538, D_001DB53C;
extern float angleAddWrapPi_Metropolis(float, float);
extern void quatFromAxisAngle_Metropolis(float *, int, float);
extern void mobyBuildJointWorldMatrix_Metropolis(Moby *, int, Vector *);
extern void vecScale_Metropolis(float *, const float *, float);
extern int playerResolveRelativeLineTrace_Metropolis(Player *, float *, float *, float *, float *, Moby *, int, int, int, int, float);
extern void vaFastDecTimeInt_Metropolis(int *);
extern Moby *gravityBombShot3Create_Metropolis(Moby *, float *, float *, int, Moby *, Player *);
extern int vehicleWeaponNetEventCreateForPlayer_Metropolis(Player *, int, Moby *, int, float *);

void tankUpdateManipulators_Metropolis(Moby *moby)
{
    Tank *tank = moby->tank;
    Player *player = tank->vehicle->player;
    register float x __asm__("$f1") = player->input->x;
    float y;
    Vector matrix[4], pos, dir;

    x *= __builtin_fabsf(x);
    {
        register float scale __asm__("$f13") = D_001DB530;
        tank->yaw = angleAddWrapPi_Metropolis(tank->yaw, x * scale);
    }
    if (tank->yaw > D_001DB534)
        tank->yaw = D_001DB534;
    if (tank->yaw < -D_001DB534)
        tank->yaw = -D_001DB534;
    quatFromAxisAngle_Metropolis(tank->yawQuat, 2, tank->yaw);

    y = player->input->y;
    if (__builtin_fabsf(y) < 0.07f)
        y = 0;
    else
        y = (y - 0.07f) / 0.93f;
    /* Preserve the pitch dead zone and EE multiply order. */
    __asm__ volatile ("" : "+f"(y));
    {
        float mag = __builtin_fabsf(y);
        __asm__ ("" : "+f"(mag));
        y *= mag;
    }
    {
        register float scale __asm__("$f13") = D_001DB540;
        __asm__ volatile ("" : "+f"(y) : "f"(scale));
        {
            register float pitch __asm__("$f12") = tank->pitch;
            __asm__ ("" : "+f"(pitch), "+f"(y));
            tank->pitch = angleAddWrapPi_Metropolis(pitch, y * scale);

        }
    }
    if (tank->pitch > D_001DB538)
        tank->pitch = D_001DB538;
    if (tank->pitch < D_001DB53C)
        tank->pitch = D_001DB53C;
    quatFromAxisAngle_Metropolis(tank->pitchQuat, 1, tank->pitch);

    mobyBuildJointWorldMatrix_Metropolis(moby, 2, matrix);
    *(UyaQuadword *)pos = *(UyaQuadword *)matrix[3];
    vecScale_Metropolis(dir, matrix[0], 0.78333336f);
    tank->result = playerResolveRelativeLineTrace_Metropolis(player, pos, dir,
        tank->hit, tank->normal, moby, 0, 0, 0, 0, 0.0055555557f);
    vaFastDecTimeInt_Metropolis(&tank->timer);
    {
        register int timer __asm__("$3") = tank->timer;
        if (timer <= 0 && (player->input->buttons & 0x28)) {
            Moby *shot = gravityBombShot3Create_Metropolis(moby, pos, dir, 0, moby, player);
            vehicleWeaponNetEventCreateForPlayer_Metropolis(player, 5, shot, 0, tank->hit);
            tank->timer = 60;
        }
    }
}
