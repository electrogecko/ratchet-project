/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern int D_001DA548;

void uiSetCurrentFontLineHeight_Metropolis(int height) {
    D_001DA548 = height;
}

int uiGetCurrentFontLineHeight_Metropolis(void) {
    return D_001DA548;
}
