/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *behaviour);

unsigned int guiPlayerHudBundleGetPrimaryAlpha_Metropolis(void *bundle)
{
    unsigned int *color = guiBehaviorGetColorPtr_Metropolis((char *)bundle + 700);

    return *color & 0xff000000u;
}
