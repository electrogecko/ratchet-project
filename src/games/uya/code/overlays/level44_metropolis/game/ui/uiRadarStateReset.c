/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

int uiRadarStateReset_Metropolis(void *radar)
{
    *(int *)((char *)radar + 8) = 0;
    __asm__ volatile("nop");
    return 0;
}
