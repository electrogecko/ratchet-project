/* shelf-compile-profile: opt_stack */

/* UI Subsystem: Match Timer HUD Handle
 *
 * uiGetMatchTimerHudHandle_Metropolis:
 *   Returns a pointer to the singleton Match Timer HUD menu handle (D_1DD3B0).
 *   On initial execution (guarded by flag D_001DD3C8 == 0), initializes the handle
 *   by registering its enter, exit, and update lifecycle callbacks via uiInitMenuHandle,
 *   then marks D_001DD3C8 = 1.
 *   Takes a context pointer (ctx) matching the UI menu handle getter signature.
 */

extern int D_001DD3C8;
extern char D_1DD3B0[8];

void uiEnterMatchTimerHud_Metropolis(void);
void uiExitMatchTimerHud_Metropolis(void);
void uiUpdateMatchTimerHud_Metropolis(void);
int uiInitMenuHandle_Metropolis(void *handle, void *enter, void *exit, void *update, int a4, int a5);

void *uiGetMatchTimerHudHandle_Metropolis(void *ctx);

void *uiGetMatchTimerHudHandle_Metropolis(void *ctx)
{
    if (!D_001DD3C8) {
        uiInitMenuHandle_Metropolis(D_1DD3B0,
            uiEnterMatchTimerHud_Metropolis,
            uiExitMatchTimerHud_Metropolis,
            uiUpdateMatchTimerHud_Metropolis,
            0, 0);
        D_001DD3C8 = 1;
    }
    return D_1DD3B0;
}
