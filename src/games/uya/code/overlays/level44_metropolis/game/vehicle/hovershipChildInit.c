// shelf-compile-profile: g8_opt_stack_nosched1_eeas_loop6_g0

#include "metropolis_quadword.h"
#include "uya_overlay_types.h"

extern void hovershipUpdateManipulators_Metropolis(Moby *owner);

void hovershipChildInit_Metropolis(Moby *moby)
{
    unsigned char *pvar = (unsigned char *)moby->pVar;
    unsigned char *child = *(unsigned char **)(pvar + 0x384);
    Moby *owner;

    clearQuadword(child + 0x270);
    owner = *(Moby **)(child + 0x2D0);
    *(float *)(child + 0x30C) = 60.0f;
    *(float *)(child + 0x308) = 60.0f;
    *(int *)(child + 0x310) = 0;
    hovershipUpdateManipulators_Metropolis(owner);
}
