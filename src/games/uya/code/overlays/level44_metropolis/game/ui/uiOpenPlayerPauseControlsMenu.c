/* shelf-compile-profile: opt_stack */

/* UI Subsystem: Player Pause Controls & Visual Submenu Navigation
 *
 * Handles transitioning the UI pause menu from the Options submenu into the
 * Controls and Visual Settings submenus.
 *
 * uiOpenPlayerPauseControlsMenu_Metropolis:
 *   Plays navigation confirm sound (soundPlayGlobalDefinition(4, 0, 0)),
 *   pushes the Controls submenu handle into the active group slot,
 *   and resets the Options submenu handle state.
 *
 * uiOpenPlayerPauseVisualMenu_Metropolis:
 *   Plays navigation confirm sound (soundPlayGlobalDefinition(4, 0, 0)),
 *   pushes the Visual Settings submenu handle into the active group slot,
 *   and resets the Options submenu handle state.
 */

void soundPlayGlobalDefinition_Metropolis(int id, int a1, int a2);
int uiGetActiveGroupIndex_Metropolis(void);
void *uiGetPlayerPauseControlsMenuHandle_Metropolis(int group);
void *uiGetPlayerPauseVisualMenuHandle_Metropolis(int group);
void uiQueueHandleInActiveGroupSlot_Metropolis(void *handle);
void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int group);
void uiResetMenuHandleState_Metropolis(void *handle);

void uiOpenPlayerPauseControlsMenu_Metropolis(void);
void uiOpenPlayerPauseVisualMenu_Metropolis(void);

void uiOpenPlayerPauseControlsMenu_Metropolis(void)
{
    soundPlayGlobalDefinition_Metropolis(4, 0, 0);
    uiQueueHandleInActiveGroupSlot_Metropolis(
        uiGetPlayerPauseControlsMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));
    uiResetMenuHandleState_Metropolis(
        uiGetPlayerPauseOptionsMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));
}

void uiOpenPlayerPauseVisualMenu_Metropolis(void)
{
    soundPlayGlobalDefinition_Metropolis(4, 0, 0);
    uiQueueHandleInActiveGroupSlot_Metropolis(
        uiGetPlayerPauseVisualMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));
    uiResetMenuHandleState_Metropolis(
        uiGetPlayerPauseOptionsMenuHandle_Metropolis(uiGetActiveGroupIndex_Metropolis()));
}
