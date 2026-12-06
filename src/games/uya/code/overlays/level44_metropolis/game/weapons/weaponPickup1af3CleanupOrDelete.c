/* shelf-compile-profile: opt_stack */

#include "uya_overlay_types.h"

extern void vaDeletePart_Metropolis(void *);
extern void vaMobyDeleteFunc_Metropolis(void *);

void weaponPickup1af3CleanupOrDelete_Metropolis(unsigned char *moby)
{
    void **parts = (void **)(*(unsigned char **)(moby + 0x68) + 0x30);
    int i = 3;

    do {
        i--;
        if (*parts != 0) {
            vaDeletePart_Metropolis(*parts);
            *parts = 0;
        }
        parts++;
    } while (i > -1);

    if (*(unsigned char **)0x249780 == moby) {
        moby[0x20] = 4;
    } else {
        vaMobyDeleteFunc_Metropolis(moby);
    }
}
