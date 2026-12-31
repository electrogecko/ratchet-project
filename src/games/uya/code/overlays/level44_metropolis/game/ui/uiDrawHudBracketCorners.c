/* shelf-compile-profile: g8_opt_stack_ps2eeas */

extern int g_uiMemoryMap_Metropolis;
extern void guiDrawHudBracketCorners_Metropolis(void *, int, int, float, float, float, float);

void uiDrawHudBracketCorners_Metropolis(int a0, int a1, float f12, float f13, float f14, float f15)
{
    if (g_uiMemoryMap_Metropolis != 0) {
        guiDrawHudBracketCorners_Metropolis((void *)(g_uiMemoryMap_Metropolis + 0x1FCA8), a0, a1, f12, f13, f14, f15);
    }
}
