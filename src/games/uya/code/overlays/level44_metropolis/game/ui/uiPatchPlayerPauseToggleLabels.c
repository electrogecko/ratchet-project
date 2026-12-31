// shelf-compile-profile: g8_opt_stack_ps2eeas_hoist

extern unsigned char D_001A5995[], D_001A5996[];
extern int D_001D8450, D_001D8454;
extern const char D_243D48[], D_243D58[];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int group);
extern int uiGetPreloadedImageMenuCellString_Metropolis(void *source, int row, int column);
extern char *vaUiMsgStringFunc_Metropolis(int id);
extern int func_120048(char *dst, const char *format, ...);

void uiPatchPlayerPauseToggleLabels_Metropolis(void)
{
    int group = 0;

    /* Unknown groups use the same labels as group zero. */
    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: break;
    case 1: group = 1; break;
    case 2: group = 2; break;
    case 3: group = 3; break;
    }

    if (D_001D8450 >= 0) {
        char *dst = (char *)uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(group), 0, D_001D8450);

        func_120048(dst, D_243D48, vaUiMsgStringFunc_Metropolis(322), vaUiMsgStringFunc_Metropolis(398),
            D_001A5995[0] ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
    }

    if (D_001D8454 >= 0) {
        char *dst = (char *)uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(group), 0, D_001D8454);

        func_120048(dst, D_243D58, vaUiMsgStringFunc_Metropolis(328),
            D_001A5996[0] ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
    }
}
