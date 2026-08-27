/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

int func_004DFAC8(unsigned char *owner, int *record)
{
    int count;
    *record = *(int *)(owner + 0x18);
    *(int **)(owner + 0x18) = record;
    count = *(int *)(owner + 0x14) - 1;
    *(int *)(owner + 0x14) = count;
    return count;
}
