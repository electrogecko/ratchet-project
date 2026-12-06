/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern int D_001D6D24;
extern int D_1A6C00[];
extern int randomIntMod_Metropolis(int);

int networkIntegrityPickOccupiedSlotIndex_Metropolis(void)
{
    int ordinal = randomIntMod_Metropolis(D_001D6D24);
    int index;

    for (index = 0; index < 0xC0; ++index) {
        int value = D_1A6C00[3 + index];

        if (value != 0) {
            --ordinal;
            if (ordinal == 0)
                return value;
        }
    }
    return 0;
}
