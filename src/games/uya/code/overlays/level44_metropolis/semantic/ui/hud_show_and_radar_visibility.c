/* HUD show paths and radar visibility controls (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void uiSelectActiveGroup_Metropolis(int groupIndex);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int widgetId, int mask, int enabled);
extern void vaWidgetSetVisible_Metropolis(int widgetId, int visible);
extern void *uiGetPlayerStatusHudHandle_Metropolis(int playerIndex);
extern int uiGetMenuHandleState_Metropolis(void *handle);

extern int *g_uiPlayerCount_Metropolis;

extern unsigned char g_uiTeamStatusHudActive_Metropolis;
extern int g_uiTeamStatusMode_Metropolis;
extern unsigned int g_uiTeamStatusLeftPair_Metropolis[2];
extern unsigned int g_uiTeamStatusRightPair_Metropolis[2];

extern int g_uiPlayerStatusVisibleFrames_Metropolis[4];
extern unsigned char g_uiPlayerStatusPending_Metropolis[4];

extern unsigned char g_uiRadarHudActive_Metropolis;

extern unsigned char g_uiRadarInsetHudActive_Metropolis;
extern int g_uiRadarInsetVisibleFrames_Metropolis;

#define UI_MODE_SELECTED_GROUP() (g_uiPlayerCount_Metropolis[0] < 2 ? 0 : 4)

/* uiShowTeamStatusHud_Metropolis  40 instructions
 * proposed : uiShowTeamStatusHud  == uiShowTeamStatusHud_Metropolis 0x49d490
 * contract : (int statusMode, const void *leftPair, const void *rightPair) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pair pointers are unchecked; group-selection failure is ignored
 * evidence : active-only path selects group 0/4 from player count, copies two words from each
 *            pair into 0x248928..34, stores mode, and shows widget 0x70000
 */
void uiShowTeamStatusHud_Metropolis(int statusMode, const void *leftPair, const void *rightPair)
{
    const unsigned int *left = (const unsigned int *)leftPair;
    const unsigned int *right = (const unsigned int *)rightPair;
    if (g_uiTeamStatusHudActive_Metropolis == 0)
        return;
    uiSelectActiveGroup_Metropolis(UI_MODE_SELECTED_GROUP());
    g_uiTeamStatusMode_Metropolis = statusMode;
    g_uiTeamStatusLeftPair_Metropolis[0] = left[0];
    g_uiTeamStatusLeftPair_Metropolis[1] = left[1];
    g_uiTeamStatusRightPair_Metropolis[0] = right[0];
    g_uiTeamStatusRightPair_Metropolis[1] = right[1];
    vaWidgetSetFrameContainerFlags_Metropolis(0x70000, 1, 1);
}

/* uiShowPlayerStatusHud_Metropolis  30 instructions
 * proposed : uiShowPlayerStatusHud  == uiShowPlayerStatusHud_Metropolis 0x49eeb0
 * contract : (int playerIndex, int visibleFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked for handle and both arrays; selection failure is ignored
 * evidence : only handle state 1 selects the player group, records frames at 0x243788,
 *            clears pending at 0x243798, and shows widget 0x20001
 */
void uiShowPlayerStatusHud_Metropolis(int playerIndex, int visibleFrames)
{
    void *handle = uiGetPlayerStatusHudHandle_Metropolis(playerIndex);
    if (uiGetMenuHandleState_Metropolis(handle) == 1) {
        uiSelectActiveGroup_Metropolis(playerIndex);
        g_uiPlayerStatusVisibleFrames_Metropolis[playerIndex] = visibleFrames;
        g_uiPlayerStatusPending_Metropolis[playerIndex] = 0;
        vaWidgetSetVisible_Metropolis(0x20001, 1);
    }
}

/* uiHideRadarHud_Metropolis  53 instructions
 * proposed : uiHideRadarHud  == uiHideRadarHud_Metropolis 0x4a0600
 * contract : (int groupIndexOrMinusOne) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : requested group and saved active group are not validated; selection failures ignored
 * evidence : active-only path clears flag 1 on IDs 0x50000..05; non--1 selector temporarily
 *            changes group and restores the group captured before any widget calls
 */
void uiHideRadarHud_Metropolis(int groupIndexOrMinusOne)
{
    int savedGroup;
    int widgetId;
    if (g_uiRadarHudActive_Metropolis == 0)
        return;
    savedGroup = uiGetActiveGroupIndex_Metropolis();
    if (groupIndexOrMinusOne != -1)
        uiSelectActiveGroup_Metropolis(groupIndexOrMinusOne);
    for (widgetId = 0x50000; widgetId <= 0x50005; ++widgetId)
        vaWidgetSetFrameContainerFlags_Metropolis(widgetId, 1, 0);
    if (groupIndexOrMinusOne != -1)
        uiSelectActiveGroup_Metropolis(savedGroup);
}

/* uiShowRadarHud_Metropolis  53 instructions
 * proposed : uiShowRadarHud  == uiShowRadarHud_Metropolis 0x4a06d8
 * contract : (int groupIndexOrMinusOne) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : requested group and saved active group are not validated; selection failures ignored
 * evidence : exact mirror of hide across IDs 0x50000..05, setting flag 1 and restoring only
 *            when the selector is not the -1 current-group sentinel
 */
void uiShowRadarHud_Metropolis(int groupIndexOrMinusOne)
{
    int savedGroup;
    int widgetId;
    if (g_uiRadarHudActive_Metropolis == 0)
        return;
    savedGroup = uiGetActiveGroupIndex_Metropolis();
    if (groupIndexOrMinusOne != -1)
        uiSelectActiveGroup_Metropolis(groupIndexOrMinusOne);
    for (widgetId = 0x50000; widgetId <= 0x50005; ++widgetId)
        vaWidgetSetFrameContainerFlags_Metropolis(widgetId, 1, 1);
    if (groupIndexOrMinusOne != -1)
        uiSelectActiveGroup_Metropolis(savedGroup);
}

/* uiShowRadarInsetTwoPanel_Metropolis  37 instructions
 * proposed : uiShowRadarInsetTwoPanel  == uiShowRadarInsetTwoPanel_Metropolis 0x4a3240
 * contract : (int visibleFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : group-selection failure is ignored
 * evidence : active-only mode group 0/4 path records frames, shows 0x80000..02, hides 0x80003
 */
void uiShowRadarInsetTwoPanel_Metropolis(int visibleFrames)
{
    if (g_uiRadarInsetHudActive_Metropolis == 0)
        return;
    uiSelectActiveGroup_Metropolis(UI_MODE_SELECTED_GROUP());
    g_uiRadarInsetVisibleFrames_Metropolis = visibleFrames;
    vaWidgetSetFrameContainerFlags_Metropolis(0x80000, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x80001, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x80002, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x80003, 1, 0);
}

/* uiShowRadarInsetSinglePanel_Metropolis  37 instructions
 * proposed : uiShowRadarInsetSinglePanel  == uiShowRadarInsetSinglePanel_Metropolis 0x4a32d8
 * contract : (int visibleFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : group-selection failure is ignored
 * evidence : active-only mode group 0/4 path records frames, shows 0x80000/03, hides 0x80001/02
 */
void uiShowRadarInsetSinglePanel_Metropolis(int visibleFrames)
{
    if (g_uiRadarInsetHudActive_Metropolis == 0)
        return;
    uiSelectActiveGroup_Metropolis(UI_MODE_SELECTED_GROUP());
    g_uiRadarInsetVisibleFrames_Metropolis = visibleFrames;
    vaWidgetSetFrameContainerFlags_Metropolis(0x80000, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x80001, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x80002, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x80003, 1, 1);
}
