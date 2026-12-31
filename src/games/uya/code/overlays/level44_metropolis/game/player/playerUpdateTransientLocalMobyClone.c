// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad, position;
    unsigned char pad1[3], alpha, pad2[12], group, enabled;
    unsigned short distance, flags;
    char pad3[186];
    Vector rotation;
} Moby;
typedef struct {
    Vector pad[10], position, rotation, pad1[6], motion;
    char pad2[4804];
    Moby *clone;
    char pad3[4396];
    Moby *moby;
} Player;

extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern float vecLength3_Metropolis(float *);
extern void vecLimit3Length_Metropolis(float *, float *, float);
extern void playerUpdateSurfBob_Metropolis(Player *);

void playerUpdateTransientLocalMobyClone_Metropolis(Player *player)
{
    if (!player->clone) {
        player->clone = vaMobyCreateFunc_Metropolis(1322, 128);
        if (!player->clone)
            goto motion;

        *(UyaQuadword *)player->clone->position = *(UyaQuadword *)player->position;
        *(UyaQuadword *)player->clone->rotation = *(UyaQuadword *)player->rotation;
        player->clone->distance = 64;
        player->clone->enabled = 1;
        player->clone->group = 0;
        player->clone->alpha = 0;
        player->clone->flags |= 0x800;
        mobyRefreshTransformBoundsAndGrid_Metropolis(player->clone);
        vaSoundMobyPlayFunc_Metropolis(0, 0, player->clone);
        {
            /* Preserve the separate clone check and reload after sound playback. */
            register Moby *check __asm__("$3") = player->clone;
            __asm__ ("" : "+r"(check));
            if (!check)
                goto motion;
        }
        __asm__ ("" : "+m"(player->clone));
    }
    {
        player->clone->alpha += 5;
        if (player->clone->alpha > 128)
            player->clone->alpha = 128;
        *(UyaQuadword *)player->clone->position = *(UyaQuadword *)player->moby->position;
        *(UyaQuadword *)player->clone->rotation = *(UyaQuadword *)player->moby->rotation;
        mobyRefreshTransformBoundsAndGrid_Metropolis(player->clone);
    }

motion:
    player->motion[2] = 0.0f;
    vecLimit3Length_Metropolis(player->motion, player->motion, vecLength3_Metropolis(player->motion) * 0.92f);
    playerUpdateSurfBob_Metropolis(player);
}
