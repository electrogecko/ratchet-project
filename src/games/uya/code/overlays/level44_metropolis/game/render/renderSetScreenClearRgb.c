/* shelf-compile-profile: opt_stack */

#include "uya_overlay_types.h"

extern unsigned long g_renderScreenClearRgbaq_Metropolis;

void renderSetScreenClearRgb_Metropolis(int red, int green, int blue)
{
    g_renderScreenClearRgbaq_Metropolis =
        (unsigned long)(long)red |
        ((unsigned long)(long)green << 8) |
        ((unsigned long)(long)blue << 16) |
        0x80000000UL;
}
