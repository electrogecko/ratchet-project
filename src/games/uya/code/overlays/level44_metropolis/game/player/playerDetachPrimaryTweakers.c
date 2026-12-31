// shelf-compile-profile: g8_opt_stack_nosched1_eeas_loop6_g0

#include "metropolis_quadword.h"

extern void *playerGetTweakerMoby_Metropolis(unsigned char *player, int id);
extern void mobyDetachManipulator_Metropolis(void *moby, void *tweaker);

void playerDetachPrimaryTweakers_Metropolis(unsigned char *player)
{
    unsigned char *cursor;
    unsigned char *tweaker;
    int i;

    if (*(short *)(player + 0x24A2) != 0)
        return;

    tweaker = player + 0x760;
    for (i = 0; i < 12; ++i) {
        cursor = player + i * 0xB0;
        if (cursor[0x761]) {
            void *moby = playerGetTweakerMoby_Metropolis(player, *(short *)(cursor + 0x802));
            if (moby) {
                mobyDetachManipulator_Metropolis(moby, tweaker);
            }
        }
        /* All slots reset, including those without a linked moby. */
        clearQuadword(cursor + 0x7A0);
        clearQuadword(cursor + 0x7C0);
        *(float *)(cursor + 0x80C) = 1.0f;
        tweaker += 0xB0;
    }
    *(short *)(player + 0x24A2) = 1;
}
