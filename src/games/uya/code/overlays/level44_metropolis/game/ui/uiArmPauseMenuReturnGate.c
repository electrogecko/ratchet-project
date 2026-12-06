/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"
extern int g_pauseMenuReturnMode_Metropolis;
extern int g_pauseMenuReturnGateReady_Metropolis;
extern int g_pauseMenuReturnPromptArg1_Metropolis;
extern int g_pauseMenuReturnPromptArg2_Metropolis;
extern int g_pauseMenuReturnPromptArg3_Metropolis;
extern unsigned char g_pauseMenuReturnPromptFlags_Metropolis;
extern void uiClearPauseMenuReturnResult_Metropolis(void);
extern void uiSetPauseMenuReturnBounds_Metropolis(int left, int right);
extern void uiSetPauseMenuReturnPadMasks_Metropolis(unsigned int acceptMask, unsigned int cancelMask);

int uiArmPauseMenuReturnGate_Metropolis(int mode, int arg1, int arg2, int arg3, int flags)
{
    if (g_pauseMenuReturnGateReady_Metropolis != 1) {
        return 0;
    }
    g_pauseMenuReturnGateReady_Metropolis = 0;
    uiClearPauseMenuReturnResult_Metropolis();
    g_pauseMenuReturnMode_Metropolis = mode;
    g_pauseMenuReturnPromptArg1_Metropolis = arg1;
    g_pauseMenuReturnPromptArg2_Metropolis = arg2;
    g_pauseMenuReturnPromptArg3_Metropolis = arg3;
    g_pauseMenuReturnPromptFlags_Metropolis = (unsigned char)flags;
    uiSetPauseMenuReturnBounds_Metropolis(0x60, 0x1A0);
    uiSetPauseMenuReturnPadMasks_Metropolis(0xFFFF, 0xFFFF);
    return 1;
}
