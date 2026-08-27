/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

int uiTextAreaWidgetGetScalePair_Metropolis(void *widget, float *outX, float *outY)
{
    register void *inner __asm__("$3") = *(void **)((char *)widget + 44);
    register int ret __asm__("$2") = 1;
    __asm__ volatile("" : "+r"(inner), "+r"(ret));
    *outX = *(float *)((char *)inner + 44);
    inner = *(void **)((char *)widget + 44);
    *outY = *(float *)((char *)inner + 48);
    return ret;
}
