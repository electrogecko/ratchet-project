// shelf-compile-profile: g8_opt_stack_nosched1_eeas_loop6_g0

#include "metropolis_quadword.h"

extern void playerZeroMovement_Metropolis(unsigned char *player);

void playerZeroMovementRemote_Metropolis(unsigned char *player)
{
    playerZeroMovement_Metropolis(player);
    player[0x4D23] = 0;
    clearQuadword(player + 0x4D50);
    player[0x4D21] = 0;
}
