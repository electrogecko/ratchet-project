/* HUD visibility and handle-state controls (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int uiGetMenuHandleState_Metropolis(void *handle);
extern int uiPauseMenuHandle_Metropolis(void *handle);
extern void uiResumeMatchTimerHud_Metropolis(void);
extern void uiSelectActiveGroup_Metropolis(int groupIndex);
extern void *uiGetMatchTimerHudHandle_Metropolis(int index);
extern void *uiGetPlayerRosterHudHandle_Metropolis(int playerIndex);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int widgetId, int mask, int enabled);

extern int *g_uiGameModeRecord_Metropolis;
extern int g_uiMatchTimerHudContext_Metropolis;
extern unsigned char g_uiMatchTimerHudPending_Metropolis;
extern unsigned char g_uiPlayerRosterHudActive_Metropolis;
extern int g_uiPlayerRosterHudContext_Metropolis[4];
extern unsigned char g_uiPlayerRosterHudPending_Metropolis[4];
extern unsigned char g_uiPlayerRosterPrimaryRequest_Metropolis[4];
extern unsigned char g_uiPlayerRosterSecondaryRequest_Metropolis[4];

#define UI_HUD_GAMEPLAY_GROUP() (g_uiGameModeRecord_Metropolis[0] < 2 ? 0 : 4)

/* uiHidePlayerRosterHud_Metropolis  31 instructions
 * proposed : uiHidePlayerRosterHud  == uiHidePlayerRosterHud_Metropolis 0x4a3448
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : silently does nothing until the roster enter callback sets its active byte
 * evidence : if active byte 0x243a64 is set, clears frame flag 1 on widget IDs
 *            0x60000 through 0x60004
 */
void uiHidePlayerRosterHud_Metropolis(void)
{
    int widgetId;
    if (g_uiPlayerRosterHudActive_Metropolis == 0)
        return;
    for (widgetId = 0x60000; widgetId <= 0x60004; ++widgetId)
        vaWidgetSetFrameContainerFlags_Metropolis(widgetId, 1, 0);
}

/* uiShowPlayerRosterHud_Metropolis  31 instructions
 * proposed : uiShowPlayerRosterHud  == uiShowPlayerRosterHud_Metropolis 0x4a34c8
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : silently does nothing until the roster is active
 * evidence : mirrors hide across the same five IDs but sets frame flag 1
 */
void uiShowPlayerRosterHud_Metropolis(void)
{
    int widgetId;
    if (g_uiPlayerRosterHudActive_Metropolis == 0)
        return;
    for (widgetId = 0x60000; widgetId <= 0x60004; ++widgetId)
        vaWidgetSetFrameContainerFlags_Metropolis(widgetId, 1, 1);
}

/* uiUpdatePlayerRosterHudVisibility_Metropolis  40 instructions
 * proposed : uiUpdatePlayerRosterHudVisibility  == uiUpdatePlayerRosterHudVisibility_Metropolis 0x4a3630
 * contract : (int playerIndex, int context) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked for every handle and array access
 * evidence : acts only in handle state 1; either request byte shows all five roster widgets,
 *            records context, and clears pending, while no requests hide them
 */
void uiUpdatePlayerRosterHudVisibility_Metropolis(int playerIndex, int context)
{
    void *handle = uiGetPlayerRosterHudHandle_Metropolis(playerIndex);
    if (uiGetMenuHandleState_Metropolis(handle) != 1)
        return;
    if (g_uiPlayerRosterSecondaryRequest_Metropolis[playerIndex] != 0 ||
        g_uiPlayerRosterPrimaryRequest_Metropolis[playerIndex] != 0) {
        g_uiPlayerRosterHudContext_Metropolis[playerIndex] = context;
        g_uiPlayerRosterHudPending_Metropolis[playerIndex] = 0;
        uiShowPlayerRosterHud_Metropolis();
    } else {
        uiHidePlayerRosterHud_Metropolis();
    }
}

/* uiHideMatchTimerHud_Metropolis  27 instructions
 * proposed : uiHideMatchTimerHud  == uiHideMatchTimerHud_Metropolis 0x4a6680
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : group selection follows the global mode record and ignores selection failure
 * evidence : selects group 0 for modes 0/1 and group 4 otherwise; only state 1 clears
 *            widget 0x40000 frame flag 1 and pauses the singleton timer handle
 */
void uiHideMatchTimerHud_Metropolis(void)
{
    void *handle;
    uiSelectActiveGroup_Metropolis(UI_HUD_GAMEPLAY_GROUP());
    handle = uiGetMatchTimerHudHandle_Metropolis(0);
    if (uiGetMenuHandleState_Metropolis(handle) == 1) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x40000, 1, 0);
        uiPauseMenuHandle_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0));
    }
}

/* uiShowMatchTimerHud_Metropolis  37 instructions
 * proposed : uiShowMatchTimerHud  == uiShowMatchTimerHud_Metropolis 0x4a6718
 * contract : (void *unused, int context) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : first argument is ignored; group selection failure is ignored
 * evidence : state 1 records context at 0x243af8, clears 0x243afc, and shows widget
 *            0x40000; state 2 resumes the handle without rewriting visibility/context
 */
void uiShowMatchTimerHud_Metropolis(void *unused, int context)
{
    void *handle;
    int state;
    (void)unused;
    handle = uiGetMatchTimerHudHandle_Metropolis(0);
    state = uiGetMenuHandleState_Metropolis(handle);
    if (state == 1) {
        uiSelectActiveGroup_Metropolis(UI_HUD_GAMEPLAY_GROUP());
        g_uiMatchTimerHudContext_Metropolis = context;
        g_uiMatchTimerHudPending_Metropolis = 0;
        vaWidgetSetFrameContainerFlags_Metropolis(0x40000, 1, 1);
    } else if (state == 2) {
        uiResumeMatchTimerHud_Metropolis();
    }
}
