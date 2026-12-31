// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef struct {
    char pad[996];
    short timer;
    char pad1[3498];
    float direction[4];
    char pad2[180];
    float upper, lower;
    int pad3;
    float offset[4], extra[4];
    unsigned short flags;
    char pad4[66];
    float distance;
    char pad5[72];
    int mode;
    char pad6[24];
    float scale;
    char pad7[4608];
    float *camera;
    int pad8[4];
    int index;
} Player;

extern struct { char pad[164]; unsigned char modes[8]; } D_001A5990;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

void playerToggleFirstPersonMode_Metropolis(Player *player, int mode)
{
    if (!mode) {
        D_001A5990.modes[player->index] = 0;
        clearQuadword(player->offset);
        clearQuadword(player->extra);
        player->scale = 1.15f;
        player->flags |= 1;
        player->upper = 1.55334306f;
        player->lower = -1.55334306f;
        player->mode = 0;
        player->timer = 0;
        return;
    }

    vecNormalizeToLength_Metropolis(player->direction, player->camera + 224, 1.0f);
    player->flags &= ~1;
    clearQuadword(player->offset);
    clearQuadword(player->extra);

    switch (mode) {
    case 2:
        D_001A5990.modes[player->index] = 2;
        player->mode = 2;
        player->upper = 1.55334306f;
        player->lower = -1.55334306f;
        player->scale = 1.15f;
        break;

    case 1:
        D_001A5990.modes[player->index] = 1;
        player->mode = 1;
        player->offset[0] = -6.0f;
        player->distance = 6.0f;
        player->upper = 1.22173047f;
        player->lower = -1.22173047f;
        player->offset[2] = 0;
        player->scale = 2.0f;
    }
}
