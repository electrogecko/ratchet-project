// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"
#include "uya_overlay_types.h"

extern void mobySetStateAndRememberPrevious_Metropolis(Moby *moby, int state, int subState);

void playerTurretChildInit_Metropolis(Moby *moby)
{
    register unsigned char *pvars __asm__("$7") = (unsigned char *)moby->pVar;
    unsigned char *child;
    UyaQuadword pos;

    *(int *)(pvars + 496) = 0;
    *(int *)(pvars + 480) = 0;
    child = *(unsigned char **)(pvars + 504);

    pos = *(UyaQuadword *)(child + 656);
    *(float *)(child + 776) = 50.0f;
    *(float *)(child + 780) = 50.0f;

    *(UyaQuadword *)moby->position = pos;
    moby->position[2] -= 1.0f;
    *(UyaQuadword *)moby->rotation = *(UyaQuadword *)(child + 672);
    mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
}
