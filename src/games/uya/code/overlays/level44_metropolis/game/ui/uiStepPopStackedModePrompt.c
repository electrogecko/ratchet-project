/* shelf-compile-profile: g8_opt_stack */
typedef int s32;

extern s32 D_001D8294;
extern s32 vaModePopStackedChange_Metropolis(s32, s32);
extern void uiClearModeChangePrompt_Metropolis(void);

void uiStepPopStackedModePrompt_Metropolis(void) {
    switch (D_001D8294) {
    case 0: {
        void (*fn)(void) = *(void (**)(void))0x248CA0;
        if (fn != 0) {
            fn();
            *(s32 *)0x248CA0 = 0;
        }
        vaModePopStackedChange_Metropolis(0, 0);
        D_001D8294++;
        break;
    }
    case 1:
        D_001D8294 = 2;
        break;
    case 2:
        uiClearModeChangePrompt_Metropolis();
        break;
    }
}
