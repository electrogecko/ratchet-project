/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

extern int D_001FC5D8;

void gfxBeginDynamicModelPass_Metropolis(void);
void gfxUpdateAndDrawDynamicModels_Metropolis(void);
void gfxFlushDynamicModelPass_Metropolis(void);
void vaVU0_addGSRegister_Metropolis(int, unsigned long);

void levelRenderLoadingDynamicModels_Metropolis(void) {
    gfxBeginDynamicModelPass_Metropolis();
    gfxUpdateAndDrawDynamicModels_Metropolis();
    gfxFlushDynamicModelPass_Metropolis();
    vaVU0_addGSRegister_Metropolis(71, 0x5360B);
    vaVU0_addGSRegister_Metropolis(78, (unsigned long)((D_001FC5D8 >> 13) | 0x1000000));
}
