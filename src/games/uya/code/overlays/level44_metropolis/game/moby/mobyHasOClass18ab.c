/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int mobyHasOClass18ab_Metropolis(void *unused, Moby *m)
{
    (void)unused;
    if (m == 0) {
        return 0;
    }
    return m->oClass == 0x18AB;
}
