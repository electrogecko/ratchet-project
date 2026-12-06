/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int mobyDecrementPackedTimerByte_Metropolis(unsigned int *packed, int amount)
{
    unsigned int word = *packed;
    int remaining = (int)word >> 24;   /* signed, deliberately */

    remaining -= amount;
    if (remaining < 0) {
        remaining = 0;
    }

    *packed = (word & 0x00FFFFFFu) | ((unsigned int)remaining << 24);
    return remaining == 0;
}
