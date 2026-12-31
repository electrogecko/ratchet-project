/* shelf-compile-profile: g8_opt_stack_ps2eeas */

extern int g_uiMemoryMap_Metropolis;
extern void guiMemoryMapRenderMissionDefOverlay_Metropolis(void *);

void uiRenderMissionDefOverlay_Metropolis(void)
{
    if (g_uiMemoryMap_Metropolis != 0) {
        guiMemoryMapRenderMissionDefOverlay_Metropolis((void *)(g_uiMemoryMap_Metropolis + 0x1FCA8));
    }
}
