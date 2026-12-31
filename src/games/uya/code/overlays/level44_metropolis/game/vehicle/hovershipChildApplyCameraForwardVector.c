// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5A54 D_001D5F30 D_001DB8A8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { u8 pad[896]; Vector forward; } Camera;

typedef struct { u8 pad[416]; int buttons; } Input;

typedef struct {
    u8 pad[800];
    short cooldown;
    u8 pad2[5874], local, pad3[2740], view, pad4[102];
    Camera *camera;
    Input *input;
} Player;

typedef struct { u8 pad[728]; Player *player; } Seat;

typedef struct {
    u8 pad[894];
    short timer;
    int pad1;
    Seat *seat;
    u8 pad2[76];
    int ammo, recharge;
    int pad3[2], ticks;
} Weapon;

typedef struct { u8 pad[16]; int value; } Model;

typedef struct {
    u8 pad[16];
    Vector pos;
    int pad2;
    Model *model;
    u8 pad3[64];
    Weapon *weapon;
    u8 pad4[44];
    int value;
} Moby;

extern Input *D_001D5A54;
extern Camera D_0024A040;
extern signed char *D_001D5F30;
extern int D_001DB8A8;
extern void vecScale_Metropolis(float *, float *, float);
extern void effectQueueScreenSprite_Metropolis(int, Moby *, unsigned, float *, int, int, int, float, float, float, float, float, float, float);
extern void playerPlaySound_Metropolis(int, Input *);
extern void vehicleWeaponFireOClass15a5Shot_Metropolis(Moby *, float *, unsigned);
extern int vaFastDecTimeShort_Metropolis(short *);

void hovershipChildApplyCameraForwardVector_Metropolis(Moby *obj)
{
    Weapon *p = obj->weapon;
    Input *input = D_001D5A54;
    Camera *camera = &D_0024A040;
    int view = 0;
    Vector aim;

    if (p->seat && p->seat->player) {
        Player *player = p->seat->player;
        input = player->input;
        camera = player->camera;
        view = player->view;
    }

    obj->value = 0;
    vecScale_Metropolis(aim, camera->forward, 250.0f);
    storeLoadedSumXYZ(aim, aim, obj->pos);
    effectQueueScreenSprite_Metropolis(view, obj, 0xff0fff0f, aim, 35, -1, 4,
                                       1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);

    if (p->ammo > 0) {
        if (++p->ticks > 10)
            p->ticks = 10;
    } else {
        p->ticks = 0;
    }

    if ((input->buttons & 0x28) && p->seat && p->seat->player &&
        !p->seat->player->cooldown && !p->timer && p->ammo > 0 && p->ticks >= 3) {
        if (!D_001D5F30[411])
            --p->ammo;
        p->recharge = 25;
        if (p->seat && p->seat->player && p->seat->player->local)
            playerPlaySound_Metropolis(D_001DB8A8, p->seat->player->input);
        vehicleWeaponFireOClass15a5Shot_Metropolis(obj, aim, 0xffffffffU);
    }

    vaFastDecTimeShort_Metropolis(&p->timer);
    if (--p->recharge <= 0 && p->ammo < 8) {
        p->recharge = 25;
        ++p->ammo;
    }
    obj->value = obj->model->value;
}
