/* shelf-compile-profile: opt_stack */

/* UI Pause Menu State Management:
 * Handles toggling menu handle lifecycle state between Active (1) and Paused (2).
 *
 * uiPauseMenuHandle_Metropolis:
 *   If current menu handle state is 1 (Active), transitions to state 2 (Paused)
 *   and returns 1 (success); otherwise returns 0.
 *
 * uiResumePausedMenuHandle_Metropolis:
 *   If current menu handle state is 2 (Paused), transitions back to state 1 (Active)
 *   and returns 1 (success); otherwise returns 0.
 */

int uiGetMenuHandleState_Metropolis(void *handle);
void uiSetMenuHandleState_Metropolis(void *handle, int state);

int uiPauseMenuHandle_Metropolis(void *handle);
int uiResumePausedMenuHandle_Metropolis(void *handle);

int uiPauseMenuHandle_Metropolis(void *handle) {
    if (uiGetMenuHandleState_Metropolis(handle) == 1) {
        uiSetMenuHandleState_Metropolis(handle, 2);
        return 1;
    }
    return 0;
}

int uiResumePausedMenuHandle_Metropolis(void *handle) {
    if (uiGetMenuHandleState_Metropolis(handle) == 2) {
        uiSetMenuHandleState_Metropolis(handle, 1);
        return 1;
    }
    return 0;
}
