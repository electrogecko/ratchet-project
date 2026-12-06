/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Moby Subsystem: Moby Owner Player Virtual Resolution
 *
 * Queries moby function table slot 0 to return owning player pointer.
 */

extern void **vaGetMobyFunctions_Metropolis(void *moby);

void *mobyGetOwnerPlayer_Metropolis(Moby *m)
{
    void **funcs;
    void *(*getOwner)(Moby *);

    if (m == 0) {
        return 0;
    }
    funcs = vaGetMobyFunctions_Metropolis(m);
    getOwner = (void *(*)(Moby *))funcs[0];
    return getOwner(m);
}
