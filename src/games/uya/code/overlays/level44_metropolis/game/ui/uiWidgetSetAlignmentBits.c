/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void uiWidgetSetAlignmentBits_Metropolis(void *widget, int alignH, int alignV)
{
    register int mask2 __asm__("$7");
    register int mask1 __asm__("$3");
    unsigned int flags = *(unsigned int *)((char *)widget + 12);
    __asm__("lui %0, 0xffff\n\tori %0, %0, 0xf9ff" : "=r"(mask1));
    alignH <<= 9;
    __asm__("lui %0, 0xffff" : "=r"(mask2));
    flags &= mask1;
    __asm__("ori %0, %0, 0xe7ff" : "+r"(mask2));
    flags |= alignH;
    alignV <<= 11;
    flags &= mask2;
    flags |= alignV;
    *(unsigned int *)((char *)widget + 12) = flags;
}
