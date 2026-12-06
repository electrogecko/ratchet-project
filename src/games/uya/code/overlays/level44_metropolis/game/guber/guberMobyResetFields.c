/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

void guberMobyResetFields_Metropolis(void *object)
{
    unsigned char *o = (unsigned char *)object;

    *(int *)(o + 0x4C) = -1;
    o[0x51] = 1;
    *(int *)(o + 0x18) = 0;
    *(int *)(o + 0x20) = 0;
    *(short *)(o + 0x1C) = 0;
    *(int *)(o + 0x24) = -1;
    *(int *)(o + 0x28) = -1;
    o[0x2C] = 0;
    *(int *)(o + 0x30) = 0;
    *(int *)(o + 0x34) = -1;
    *(int *)(o + 0x48) = -1;
    *(int *)(o + 0x38) = -1;
    *(int *)(o + 0x44) = -1;
    *(int *)(o + 0x3C) = -1;
    do {
        *(int *)(o + 0x40) = -1;
        o[0x50] = 0;
    } while (0);
}
