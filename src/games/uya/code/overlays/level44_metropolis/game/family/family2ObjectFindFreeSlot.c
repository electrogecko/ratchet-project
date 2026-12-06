/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct {
    unsigned char pad0[0x31];
    unsigned char active;
    unsigned char pad1[0x44 - 0x32];
} Family2Obj;

extern Family2Obj g_family2ObjectTable_Metropolis[];

int family2ObjectFindFreeSlot_Metropolis(void)
{
    int i;
    for (i = 0; i < 0x32; ++i) {
        if (g_family2ObjectTable_Metropolis[i].active == 0) {
            return i;
        }
    }
    return -1;
}
