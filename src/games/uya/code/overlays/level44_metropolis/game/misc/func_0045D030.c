/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern unsigned int D_001D7420;

int func_0045D030(void)
{
    int res = 0;
    if (0x1CFFFF < D_001D7420)
        return res;
    res = (0x1D0000 - D_001D7420) >> 2;
    return res;
}
