// shelf-compile-profile: g64_opt_stack_nofollow_ps2eeas_g64
// shelf-hoist-only: D_001D835C D_1D8390

typedef struct {
    int id;
    void (*callback)(void);
    int index;
} Option;

typedef struct {
    unsigned char pad[4];
    unsigned char first, second, third;
    unsigned char reserved;
    int mode;
    unsigned char gap[161];
    unsigned char toggle;
} Settings;

extern int D_001D835C;
extern Option D_1D8390[5];
extern Settings D_1A5990;
extern int D_241520;
extern const char D_243C78[], D_243C80[], D_243C88[], D_243C90[];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int group);
extern int uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int column, int row);
extern const char *vaUiMsgStringFunc_Metropolis(int id);
extern int func_120048(char *dst, const char *format, ...);

void uiPatchPlayerPauseVisualOptionLabels_Metropolis(void)
{
    int source = 0;
    int i;

    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: source = 0; break;
    case 1: source = 1; break;
    case 2: source = 2; break;
    case 3: source = 3; break;
    }

    /* Leave unrecognized rows untouched. Two actions use a blank value. */
    for (i = 0; i < D_001D835C; i++) {
        switch (D_1D8390[i].id) {
        case 326:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C78, vaUiMsgStringFunc_Metropolis(326));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C80,
                D_1A5990.mode ? vaUiMsgStringFunc_Metropolis(567) : vaUiMsgStringFunc_Metropolis(566));
            break;
        case 328:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C78, vaUiMsgStringFunc_Metropolis(328));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C80,
                D_1A5990.third ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
            break;
        case 564:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C78, vaUiMsgStringFunc_Metropolis(564));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C88);
            break;
        case 563:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C78, vaUiMsgStringFunc_Metropolis(563));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C88);
            break;
        case 1288:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C78, vaUiMsgStringFunc_Metropolis(1288));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C80,
                D_1A5990.toggle ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
            break;
        case 1289:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C78, vaUiMsgStringFunc_Metropolis(1289));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C80,
                D_241520 ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
            break;
        case 398:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C90, vaUiMsgStringFunc_Metropolis(322), vaUiMsgStringFunc_Metropolis(398));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C80,
                D_1A5990.second ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
            break;
        case 397:
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 0, i), D_243C90, vaUiMsgStringFunc_Metropolis(322), vaUiMsgStringFunc_Metropolis(397));
            func_120048((char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(source), 1, i), D_243C80,
                D_1A5990.first ? vaUiMsgStringFunc_Metropolis(373) : vaUiMsgStringFunc_Metropolis(374));
            break;
        }
    }
}
