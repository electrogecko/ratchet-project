/* shelf-compile-profile: g8_opt_stack */
typedef int s32;

extern s32 D_001D8294;
extern s32 D_001D829C;
extern void uiRunModeChangeSaveCallback_Metropolis(void);
extern void modeOverlayRequestAsyncSavePrompt_Metropolis(void *, s32, s32);
extern void uiDrawModeChangePromptText_Metropolis(void);
extern void uiApplyModeChangePromptDecision_Metropolis(void);
extern void func_1950F8(s32);
extern void uiClearModeChangePrompt_Metropolis(void);

void uiStepTimedAsyncSavePrompt_Metropolis(void) {
    switch (D_001D8294) {
    case 0:
        modeOverlayRequestAsyncSavePrompt_Metropolis(uiRunModeChangeSaveCallback_Metropolis, 0, 0);
        uiDrawModeChangePromptText_Metropolis();
        D_001D829C = 0x1E;
        D_001D8294++;
        break;
    case 1:
        uiDrawModeChangePromptText_Metropolis();
        {
            s32 v = D_001D829C;
            if (v > 0) {
                D_001D829C = --v;
            }
            D_001D829C = v;
            if (v == 0) {
                uiApplyModeChangePromptDecision_Metropolis();
            }
        }
        break;
    case 2: {
        s32 v1 = *(s32 *)0x240578;
        if (v1 == 1 || v1 == 0x12) {
            func_1950F8(1);
        }
        uiClearModeChangePrompt_Metropolis();
        break;
    }
    }
}
