/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern int g_pauseMenuReturnGateReady_Metropolis;
extern int g_pauseMenuReturnResult_Metropolis;

void uiResetPauseMenuReturnGate_Metropolis(void) {
    g_pauseMenuReturnResult_Metropolis = 0;
    g_pauseMenuReturnGateReady_Metropolis = 1;
}
