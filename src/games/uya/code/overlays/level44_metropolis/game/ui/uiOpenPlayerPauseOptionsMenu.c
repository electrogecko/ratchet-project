#include "uya_overlay_types.h"

extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(void *);
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int);
extern void uiResetMenuHandleState_Metropolis(void *);

void uiOpenPlayerPauseOptionsMenu_Metropolis(void)
{
    uiQueueHandleInActiveGroupSlot_Metropolis(
        uiGetPlayerPauseOptionsMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis())
    );
    uiResetMenuHandleState_Metropolis(
        uiGetPlayerPauseRootMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis())
    );
}
