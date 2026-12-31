/* shelf-compile-profile: g8_opt_stack_ps2eeas */

extern int g_uiMemoryMap_Metropolis;
extern void guiMemoryMapUpdatePlayerHudBundles_Metropolis(void *);

void uiUpdateHudMemoryMapBundles_Metropolis(void)
{
    if (g_uiMemoryMap_Metropolis != 0) {
        guiMemoryMapUpdatePlayerHudBundles_Metropolis((void *)(g_uiMemoryMap_Metropolis + 0x1FCA8));
    }
}
