/* shelf-compile-profile: g8_opt_stack */
typedef int s32;

extern s32 D_001D8294;
extern s32 D_001D82A0;
extern void func_004A7578(void);
extern void func_004A75A8(void);
extern void modeOverlayRequestAsyncConfirmPrompt_Metropolis(void *, s32, void *);
extern void uiDrawModeChangePromptText_Metropolis(void);
extern void uiApplyModeChangePromptDecision_Metropolis(void);
extern void uiClearModeChangePrompt_Metropolis(void);

void uiStepTimedAsyncConfirmPrompt_Metropolis(void) {
    switch (D_001D8294) {
    case 0:
        modeOverlayRequestAsyncConfirmPrompt_Metropolis(func_004A7578, 0, func_004A75A8);
        uiDrawModeChangePromptText_Metropolis();
        D_001D82A0 = 0x1E;
        D_001D8294++;
        break;
    case 1:
        uiDrawModeChangePromptText_Metropolis();
        {
            s32 v = D_001D82A0;
            if (v > 0) {
                D_001D82A0 = --v;
            }
            D_001D82A0 = v;
            if (v == 0) {
                uiApplyModeChangePromptDecision_Metropolis();
            }
        }
        break;
    case 2:
        uiClearModeChangePrompt_Metropolis();
        break;
    }
}
