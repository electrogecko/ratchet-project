/* shelf-compile-profile: g8_opt_stack */
typedef int s32;

extern s32 D_001D8294;
extern void uiClearModeChangePrompt_Metropolis(void);

void uiStepImmediateModeChangePrompt_Metropolis(void) {
    switch (D_001D8294) {
    case 0:
        D_001D8294 = 1;
        break;
    case 1:
        D_001D8294 = 2;
        break;
    case 2:
        uiClearModeChangePrompt_Metropolis();
        break;
    }
}
