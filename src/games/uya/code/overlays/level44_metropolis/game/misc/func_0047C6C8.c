/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void func_0047C6C8(int owner, unsigned char *record)
{
    if (*(int *)(record + 0x14C) == 0) {
        *(int *)(record + 0x144) = owner;
        *(int *)(record + 0x14C) = 1;
        *(short *)(record + 0x140) = 0;
        *(short *)(record + 0x142) = 0;
        *(int *)(record + 0x148) = 0;
    }
}
