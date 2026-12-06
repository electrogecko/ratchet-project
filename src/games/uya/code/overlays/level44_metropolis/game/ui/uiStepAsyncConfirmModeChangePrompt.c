/* shelf-compile-profile: g8_opt_stack */
typedef int s32;

extern s32 D_001D8294;
extern void func_004A7578(void);
extern void func_004A75A0(void);
extern void modeOverlayRequestAsyncConfirmPrompt_Metropolis(void *, s32, void *);
extern s32 vaModeRequestChange_Metropolis(s32, s32, s32, s32, s32);
extern void uiClearModeChangePrompt_Metropolis(void);

void uiStepAsyncConfirmModeChangePrompt_Metropolis(void) {
    switch (D_001D8294) {
    case 0:
        modeOverlayRequestAsyncConfirmPrompt_Metropolis(func_004A7578, 0, func_004A75A0);
    case 1:
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        D_001D8294++;
        break;
    case 2:
        uiClearModeChangePrompt_Metropolis();
        break;
    }
}
