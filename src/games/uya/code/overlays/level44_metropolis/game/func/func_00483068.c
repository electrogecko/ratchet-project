/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

void func_00483068(void *moby, int set)
{
    unsigned char *flag = (unsigned char *)moby + 0xBE;

    if (set) {
        *flag = (unsigned char)(*flag | 0x04);
    } else {
        *flag = (unsigned char)(*flag & 0xFB);
    }
}
