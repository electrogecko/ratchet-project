/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiLegacyHasPlayerRosterHudRequest */

/* Player-roster backend state and compatibility routing (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaGetMissionDef_Metropolis(int playerIndex);
extern int uiGetPlayerRosterSlotDirty_Metropolis(int playerIndex);
extern void uiClearPlayerRosterSlotDirty_Metropolis(int playerIndex);
extern void uiClearPlayerRosterVisibilityState_Metropolis(int playerIndex);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int widgetId, int mask, int enabled);
extern void *uiGetRadarHudHandle_Metropolis(int playerIndex);
extern int uiGetMenuHandleState_Metropolis(void *handle);
extern void uiHideRadarHud_Metropolis(int selector);
extern void uiShowRadarHud_Metropolis(int selector);

extern void uiSetPlayerRosterPrimaryFlag_Metropolis(int playerIndex, int enabled);
extern int uiGetPlayerRosterSecondaryFlag_Metropolis(int playerIndex);
extern void uiSetPlayerRosterSecondaryFlag_Metropolis(int playerIndex, int enabled);
extern void uiLegacySetPlayerRosterPrimaryFlag_Metropolis(int playerIndex, int enabled);
extern int uiLegacyGetPlayerRosterSecondaryFlag_Metropolis(int playerIndex);
extern void uiLegacySetPlayerRosterSecondaryFlag_Metropolis(int playerIndex, int enabled);
extern void uiUpdatePlayerRosterHudVisibility_Metropolis(int playerIndex, int visibleFrames);

extern int *g_uiPlayerCount_Metropolis;
extern int g_uiLevelId_Metropolis;
extern unsigned char *g_uiWorldState_Metropolis;

extern unsigned char g_uiRadarHudActive_Metropolis;
extern unsigned char g_uiLegacyRosterPrompt_Metropolis[4];
extern int g_uiLegacyRosterPromptTicks_Metropolis[4];
extern unsigned char g_uiLegacyRosterPrimaryRequest_Metropolis[4];
extern unsigned char g_uiLegacyRosterSecondaryRequest_Metropolis[4];
extern int g_uiLegacyRosterVisibleFrames_Metropolis[4];
extern unsigned char g_uiLegacyRosterPending_Metropolis[4];

extern unsigned char g_uiPlayerRosterHudActive_Metropolis;
extern unsigned char g_uiPlayerRosterPrompt_Metropolis[4];
extern unsigned char g_uiPlayerRosterPrimaryRequest_Metropolis[4];
extern unsigned char g_uiPlayerRosterSecondaryRequest_Metropolis[4];

extern int g_uiRosterVisibilityState_Metropolis[4];
extern int g_uiRosterVisibilityTicks_Metropolis[4];
extern int g_uiRosterVisibilityInitialTicks_Metropolis;

/* uiLegacyHasPlayerRosterHudRequest_Metropolis  15 instructions
 * proposed : uiLegacyHasPlayerRosterHudRequest  == uiLegacyHasPlayerRosterHudRequest_Metropolis 0x4a07b0
 * contract : (int playerIndex) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : ORs legacy request bytes 0x248a90 and 0x248a98 after normalization
 */

/* uiLegacyHasPlayerRosterHudRequest_Metropolis  15 instructions
 * proposed : uiLegacyHasPlayerRosterHudRequest  == uiLegacyHasPlayerRosterHudRequest_Metropolis 0x4a07b0
 * contract : (int playerIndex) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : ORs legacy request bytes 0x248a90 and 0x248a98 after normalization
 */
int uiLegacyHasPlayerRosterHudRequest_Metropolis(int playerIndex)
{
    return g_uiLegacyRosterPrimaryRequest_Metropolis[playerIndex] != 0 ||
           g_uiLegacyRosterSecondaryRequest_Metropolis[playerIndex] != 0;
}