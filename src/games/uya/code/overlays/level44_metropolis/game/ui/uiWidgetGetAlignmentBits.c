/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void uiWidgetGetAlignmentBits_Metropolis(void *widget, int *outAlignH, int *outAlignV)
{
    unsigned int flags1 = *(unsigned int *)((char *)widget + 12);
    *outAlignH = (flags1 >> 9) & 3;
    register unsigned int flags2 __asm__("$3") = *(unsigned int *)((char *)widget + 12);
    __asm__ volatile("" : "+r"(flags2));
    *outAlignV = (flags2 >> 11) & 3;
}
