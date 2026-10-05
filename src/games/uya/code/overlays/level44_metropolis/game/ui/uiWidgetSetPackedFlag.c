/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

void uiWidgetSetPackedFlag_Metropolis(void *widget, unsigned int mask, int enabled)
{
    unsigned int *flags = (unsigned int *)((unsigned char *)widget + 0x0C);
    if (enabled != 0) {
        *flags |= mask;
    } else {
        *flags &= ~mask;
    }
}
