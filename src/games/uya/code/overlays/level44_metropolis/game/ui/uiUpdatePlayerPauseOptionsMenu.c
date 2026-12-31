// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D8458

typedef struct {
    unsigned char reserved[0x1C4];
    unsigned pressed;
    unsigned unknown;
    int mode;
    unsigned char tail[0x3F0];
} Controller;

extern int D_001D8458;
extern unsigned char D_00242B2C;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int group);
extern void uiSetPlayerGroupRecordState5_Metropolis(int group, int value);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int index);
extern void uiUpdatePreloadedImageMenu_Metropolis(void *image, unsigned pressed);
extern void uiRefreshPlayerPauseOptionSelection_Metropolis(void);
extern void uiHandlePlayerPauseOptionsInput_Metropolis(void *menu, unsigned pressed);
extern void uiPatchPlayerPauseToggleLabels_Metropolis(void);
extern int uiPollPauseMenuReturnGate_Metropolis(void);
extern int uiGetPauseMenuReturnResult_Metropolis(void);
extern void levelRequestBlockingReload_Metropolis(int level, int mode);
extern void func_1950F8(int value);
extern int uiHasPendingPauseControlsReturn_Metropolis(void);
extern void uiClearPendingPauseControlsReturn_Metropolis(void);
extern void uiResetMenuHandleState_Metropolis(void *menu);
extern void *uiGetPauseControlsReturnHandle_Metropolis(void);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(void *menu);

void uiUpdatePlayerPauseOptionsMenu_Metropolis(void *menu)
{
    int index = 0;
    unsigned pressed;
    unsigned char *player = vaGetMissionDef_Metropolis(uiGetActiveGroupIndex_Metropolis());

    switch (D_001D8458) {
    case 0:
        (*(Controller **)(player + 0x2534))->mode = 2;
        pressed = (*(Controller **)(player + 0x2534))->pressed;
        uiSetPlayerGroupRecordState5_Metropolis(uiGetActiveGroupIndex_Metropolis(), 10);
        switch (uiGetActiveGroupIndex_Metropolis()) {
        case 0: index = 0; break;
        case 1: index = 1; break;
        case 2: index = 2; break;
        case 3: index = 3; break;
        }
        uiUpdatePreloadedImageMenu_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(index), pressed);
        uiRefreshPlayerPauseOptionSelection_Metropolis();
        uiHandlePlayerPauseOptionsInput_Metropolis(menu, pressed);
        uiPatchPlayerPauseToggleLabels_Metropolis();
        break;
    case 1:
        if (!uiPollPauseMenuReturnGate_Metropolis()) {
            D_001D8458 = 0;
            if (uiGetPauseMenuReturnResult_Metropolis() == 1) {
                levelRequestBlockingReload_Metropolis(-1, 1);
                func_1950F8(8);
            }
        }
        break;
    }

    if (uiHasPendingPauseControlsReturn_Metropolis()) {
        uiClearPendingPauseControlsReturn_Metropolis();
        uiResetMenuHandleState_Metropolis(menu);
        if (!D_00242B2C)
            uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPauseControlsReturnHandle_Metropolis());
    }
}
