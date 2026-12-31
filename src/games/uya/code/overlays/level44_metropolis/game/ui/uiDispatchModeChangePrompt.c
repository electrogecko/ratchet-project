/* shelf-compile-profile: g8_opt_stack_ps2eeas_hoist */

extern int D_001D8290;
extern void uiStepAsyncLoadModeChangePrompt_Metropolis(void);
extern void uiStepAsyncSaveModeChangePrompt_Metropolis(void);
extern void uiStepAsyncConfirmModeChangePrompt_Metropolis(void);
extern void uiStepTimedAsyncSavePrompt_Metropolis(void);
extern void uiStepTimedAsyncConfirmPrompt_Metropolis(void);
extern void uiStepImmediateModeChangePrompt_Metropolis(void);
extern void uiStepMarkDirtyModeChangePrompt_Metropolis(void);
extern void uiStepPopStackedModePrompt_Metropolis(void);
extern void vaModePopStackedChange_Metropolis(int, int);

void uiDispatchModeChangePrompt_Metropolis(void) {
    switch (D_001D8290) {
    case 1: uiStepAsyncLoadModeChangePrompt_Metropolis(); break;
    case 2: uiStepAsyncSaveModeChangePrompt_Metropolis(); break;
    case 3: uiStepAsyncConfirmModeChangePrompt_Metropolis(); break;
    case 7: uiStepTimedAsyncSavePrompt_Metropolis(); break;
    case 8: uiStepTimedAsyncConfirmPrompt_Metropolis(); break;
    case 5: uiStepImmediateModeChangePrompt_Metropolis(); break;
    case 4: uiStepMarkDirtyModeChangePrompt_Metropolis(); break;
    case 6: uiStepPopStackedModePrompt_Metropolis(); break;
    case 0: default: vaModePopStackedChange_Metropolis(0, 0); break;
    }
}
