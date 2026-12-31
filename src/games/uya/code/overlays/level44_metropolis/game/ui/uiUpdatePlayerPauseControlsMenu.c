// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D856C

typedef struct {
    unsigned char reserved[0x1C4];
    unsigned pressed;
    unsigned unknown;
    int mode;
    unsigned char tail[0x3F0];
} Controller;

extern Controller D_225900[];
extern int D_001D856C;
extern unsigned char D_00242B2C;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int group);
extern void uiSetPlayerGroupRecordState5_Metropolis(int group, int value);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int index);
extern void uiUpdatePreloadedImageMenu_Metropolis(void *image, unsigned pressed);
extern void uiHandlePlayerPauseControlsInput_Metropolis(void *menu);
extern void uiPatchPlayerPauseControlsOptionLabels_Metropolis(void);
extern void uiPopulatePauseControlsBindingText_Metropolis(void);
extern void uiMeasureAllPauseControlsBindingLabels_Metropolis(void);
extern void uiUpdatePauseControlsSensitivitySlider_Metropolis(void);
extern int uiHasPendingPauseControlsReturn_Metropolis(void);
extern void uiClearPendingPauseControlsReturn_Metropolis(void);
extern void uiResetMenuHandleState_Metropolis(void *menu);
extern void *uiGetPauseControlsReturnHandle_Metropolis(void);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(void *menu);

void uiUpdatePlayerPauseControlsMenu_Metropolis(void *menu)
{
    int index = 0;
    Controller **pad;
    unsigned pressed;

    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: index = 0; break;
    case 1: index = 1; break;
    case 2: index = 2; break;
    case 3: index = 3; break;
    }

    pad = (Controller **)(vaGetMissionDef_Metropolis(uiGetActiveGroupIndex_Metropolis()) + 0x2534);
    (*pad)->mode = 2;
    pressed = (*pad)->pressed;
    D_001D856C = *pad - D_225900;

    uiSetPlayerGroupRecordState5_Metropolis(uiGetActiveGroupIndex_Metropolis(), 10);
    uiUpdatePreloadedImageMenu_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(index), pressed);
    uiHandlePlayerPauseControlsInput_Metropolis(menu);
    uiPatchPlayerPauseControlsOptionLabels_Metropolis();
    uiPopulatePauseControlsBindingText_Metropolis();
    uiMeasureAllPauseControlsBindingLabels_Metropolis();
    uiUpdatePauseControlsSensitivitySlider_Metropolis();

    if (uiHasPendingPauseControlsReturn_Metropolis()) {
        uiClearPendingPauseControlsReturn_Metropolis();
        uiResetMenuHandleState_Metropolis(menu);
        if (!D_00242B2C)
            uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPauseControlsReturnHandle_Metropolis());
    }
}
