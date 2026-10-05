/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern void gfxDrawWorldSpaceLineEffect_Metropolis(
    float scale, const void *start, const void *direction,
    const unsigned int *colors, int flags);

void tankDrawCallback_Metropolis(Moby *moby) {
    char *pvar = (char *)moby->pVar;
    if (*(int *)(pvar + 0x164)) {
        gfxDrawWorldSpaceLineEffect_Metropolis(
            1.0f,
            pvar + 0x120,
            pvar + 0x130,
            0,
            1);
    }
}
