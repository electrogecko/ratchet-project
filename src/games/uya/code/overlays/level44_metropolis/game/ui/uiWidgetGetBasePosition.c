/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void uiWidgetGetBasePosition_Metropolis(void *widget, float *outX, float *outY)
{
    *outX = *(float *)((char *)widget + 16);
    __asm__ volatile("lwc1 $f1, 20(%0)\n\tswc1 $f1, 0(%1)" : : "r"(widget), "r"(outY));
}
