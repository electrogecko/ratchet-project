/* shelf-compile-profile: g8_opt_stack */
typedef int s32;

extern s32 D_001D8294;
extern void uiRunModeChangeSaveCallback_Metropolis(void);
extern void modeOverlayRequestAsyncLoadPrompt_Metropolis(void *, s32, s32);
extern s32 vaModeRequestChange_Metropolis(s32, s32, s32, s32, s32);
extern void uiClearModeChangePrompt_Metropolis(void);

void uiStepAsyncLoadModeChangePrompt_Metropolis(void) {
    switch (D_001D8294) {
    case 0:
        modeOverlayRequestAsyncLoadPrompt_Metropolis(uiRunModeChangeSaveCallback_Metropolis, 0, 0);
    case 1:
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        D_001D8294++;
        break;
    case 2:
        uiClearModeChangePrompt_Metropolis();
        break;
    }
}
