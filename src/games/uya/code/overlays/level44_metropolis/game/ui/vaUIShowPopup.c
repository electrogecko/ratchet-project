/* shelf-compile-profile: g8_opt_stack_ps2eeas */

extern int g_uiMemoryMap_Metropolis;
extern void guiTextWidgetCopyString_Metropolis(void *, int, void *, int);

void vaUIShowPopup_Metropolis(void *a0, int a1, int a2)
{
    if (g_uiMemoryMap_Metropolis != 0) {
        guiTextWidgetCopyString_Metropolis((void *)(g_uiMemoryMap_Metropolis + 0x1FCA8), a2, a0, a1);
    }
}
