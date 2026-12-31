/* shelf-compile-profile: g8_opt_stack_ps2eeas */

#include "uya_overlay_types.h"
extern unsigned char *g_guiMemoryMapBase_Metropolis;
extern void *g_currentHudCanvas_Metropolis;
extern void guiMemoryMapRenderPlayerHudBundle_Metropolis(void *, void *);

void uiRenderPlayerHudBundle_Metropolis(void)
{
    if (g_guiMemoryMapBase_Metropolis)
        guiMemoryMapRenderPlayerHudBundle_Metropolis(g_guiMemoryMapBase_Metropolis + 0x1fca8, g_currentHudCanvas_Metropolis);
}
