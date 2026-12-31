// shelf-compile-profile: g8_opt_stack_nosched1_eeas_loop6_g0

#include "metropolis_quadword.h"

extern void playerClearMovementAssistScalars_Metropolis(unsigned char *player);

void playerZeroMovement_Metropolis(unsigned char *player)
{
    clearQuadword(player + 0x140);
    playerClearMovementAssistScalars_Metropolis(player);

    *(int *)(player + 0x1A0) = 0;
    clearQuadword(player + 0x130);
    *(int *)(player + 0xFD4) = 0;
    clearQuadword(player + 0x120);
    *(int *)(player + 0x1A8) = 0;
    clearQuadword(player + 0x140);
    clearQuadword(player + 0x150);
    clearQuadword(player + 0x160);
    clearQuadword(player + 0x190);
    clearQuadword(player + 0xC0);
}
