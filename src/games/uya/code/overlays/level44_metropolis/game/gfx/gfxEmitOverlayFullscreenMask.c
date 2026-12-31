// shelf-compile-profile: g8_opt_stack_stripsetup_ps2eeas_g0

#include "metropolis_screen_strips.h"

extern short D_00228700[];

void gfxEmitOverlayFullscreenMask_Metropolis(void)
{
    emitScreenStrips(D_00228700[168], D_00228700[169], 1);
}
