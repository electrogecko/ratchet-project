// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D8570

extern int D_001D8570;
extern char D_00248F10[4], D_00243EB0[];
extern char *D_002B3100[][3];
extern int D_003B7C98[][4][3];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern char *uiGetPreloadedImageMenuCellString_Metropolis(void *, int, int);
extern int func_120048(char *, const char *, ...);

void uiPatchPlayerPauseControlsOptionLabels_Metropolis(void)
{
    register int index __asm__("$21") = 0;
    int group = uiGetActiveGroupIndex_Metropolis();
    int i;

    switch (group) {
    case 0: break;
    case 1: index = 1; break;
    case 2: index = 2; break;
    case 3: index = 3; break;
    }

    for (i = 0; i < D_001D8570; i++) {
        char *cell;

        /* Retail tests the symbol address itself, so the special label is normally skipped. */
        if (i == 2 && !D_00248F10) {
            cell = uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(index), 1, 2);
            func_120048(cell, D_00243EB0,
                D_002B3100[i][D_003B7C98[i][group][0] ? 0 : 1]);
        } else if (i != 3) {
            cell = uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(index), 1, i);
            func_120048(cell, D_00243EB0,
                D_002B3100[i][D_003B7C98[i][group][0]]);
        }
    }
}
