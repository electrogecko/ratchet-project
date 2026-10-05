/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);

void mobyRenderClearVuScratchPoseBuffer_Metropolis(void) {
    memFill32_Metropolis((void *)0x70003A00, 0x40000000, 0x3C0);
}
