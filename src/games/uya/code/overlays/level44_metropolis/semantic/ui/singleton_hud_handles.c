/* Singleton HUD/menu handle construction (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_uiTeamStatusHudHandle_Metropolis[];       /* 0x248908 */
extern int g_uiTeamStatusHudHandleInitialized_Metropolis;        /* 0x248920 */
extern unsigned char g_uiRadarInsetHudHandle_Metropolis[];       /* 0x248ac0 */
extern int g_uiRadarInsetHudHandleInitialized_Metropolis;        /* 0x248ad8 */
extern unsigned char g_uiMatchTimerHudHandle_Metropolis[];       /* 0x248c40 */
extern int g_uiMatchTimerHudHandleInitialized_Metropolis;        /* 0x248c58 */
extern unsigned char g_uiPauseControlsReturnHandle_Metropolis[]; /* 0x248e48 */
extern int g_uiPauseControlsReturnHandleInitialized_Metropolis;  /* 0x248e60 */

extern void *uiInitMenuHandle_Metropolis(
    void *handle, void *enter, void *exit, void *update, void *preRender, void *postRender);
extern void uiEnterTeamStatusHud_Metropolis(void);
extern void uiExitTeamStatusHud_Metropolis(void);
extern void uiEnterRadarInsetHud_Metropolis(void);
extern void uiExitRadarInsetHud_Metropolis(void);
extern void uiEnterMatchTimerHud_Metropolis(void);
extern void uiExitMatchTimerHud_Metropolis(void);
extern void uiUpdateMatchTimerHud_Metropolis(void);

/* uiGetTeamStatusHudHandle_Metropolis  27 instructions
 * proposed : uiGetTeamStatusHudHandle  == uiGetTeamStatusHudHandle_Metropolis 0x49de58
 * contract : (int handleIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : handleIndex indexes a one-entry stack table without a bound
 * evidence : lazily initializes handle 0x248908 with enter 0x49c770, exit 0x49de38, update
 *            0x49d540, null render callbacks, then returns table[handleIndex]
 */
void *uiGetTeamStatusHudHandle_Metropolis(int handleIndex)
{
    void *handles[1];

    if (g_uiTeamStatusHudHandleInitialized_Metropolis == 0) {
        uiInitMenuHandle_Metropolis(
            g_uiTeamStatusHudHandle_Metropolis,
            (void *)uiEnterTeamStatusHud_Metropolis,
            (void *)uiExitTeamStatusHud_Metropolis,
            (void *)0x0049d540,
            0,
            0);
        g_uiTeamStatusHudHandleInitialized_Metropolis = 1;
    }
    handles[0] = g_uiTeamStatusHudHandle_Metropolis;
    return handles[handleIndex];
}

/* uiGetRadarInsetHudHandle_Metropolis  27 instructions
 * proposed : uiGetRadarInsetHudHandle  == uiGetRadarInsetHudHandle_Metropolis 0x4a33d8
 * contract : (int handleIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : handleIndex indexes a one-entry stack table without a bound
 * evidence : lazily initializes handle 0x248ac0 with enter 0x4a2e88, exit 0x4a33b8, update
 *            0x4a3380, and null render callbacks
 */
void *uiGetRadarInsetHudHandle_Metropolis(int handleIndex)
{
    void *handles[1];

    if (g_uiRadarInsetHudHandleInitialized_Metropolis == 0) {
        uiInitMenuHandle_Metropolis(
            g_uiRadarInsetHudHandle_Metropolis,
            (void *)uiEnterRadarInsetHud_Metropolis,
            (void *)uiExitRadarInsetHud_Metropolis,
            (void *)0x004a3380,
            0,
            0);
        g_uiRadarInsetHudHandleInitialized_Metropolis = 1;
    }
    handles[0] = g_uiRadarInsetHudHandle_Metropolis;
    return handles[handleIndex];
}

/* uiGetMatchTimerHudHandle_Metropolis  20 instructions
 * proposed : uiGetMatchTimerHudHandle  == uiGetMatchTimerHudHandle_Metropolis 0x4a71c0
 * contract : (void) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes handle 0x248c40 with enter/exit/update callbacks and null
 *            pre/post render callbacks, then returns the singleton
 */
void *uiGetMatchTimerHudHandle_Metropolis(void)
{
    if (g_uiMatchTimerHudHandleInitialized_Metropolis == 0) {
        uiInitMenuHandle_Metropolis(
            g_uiMatchTimerHudHandle_Metropolis,
            (void *)uiEnterMatchTimerHud_Metropolis,
            (void *)uiExitMatchTimerHud_Metropolis,
            (void *)uiUpdateMatchTimerHud_Metropolis,
            0,
            0);
        g_uiMatchTimerHudHandleInitialized_Metropolis = 1;
    }
    return g_uiMatchTimerHudHandle_Metropolis;
}

/* uiGetPauseControlsReturnHandle_Metropolis  17 instructions
 * proposed : uiGetPauseControlsReturnHandle  == uiGetPauseControlsReturnHandle_Metropolis 0x4adb10
 * contract : (void) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes handle 0x248e48 with all five callbacks null and returns it
 */
void *uiGetPauseControlsReturnHandle_Metropolis(void)
{
    if (g_uiPauseControlsReturnHandleInitialized_Metropolis == 0) {
        uiInitMenuHandle_Metropolis(g_uiPauseControlsReturnHandle_Metropolis, 0, 0, 0, 0, 0);
        g_uiPauseControlsReturnHandleInitialized_Metropolis = 1;
    }
    return g_uiPauseControlsReturnHandle_Metropolis;
}
