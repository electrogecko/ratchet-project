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
int uiLegacyHasPlayerRosterHudRequest_Metropolis(int playerIndex)
{
    return g_uiLegacyRosterPrimaryRequest_Metropolis[playerIndex] != 0 ||
           g_uiLegacyRosterSecondaryRequest_Metropolis[playerIndex] != 0;
}

/* uiLegacySetPlayerRosterPromptFlag_Metropolis  50 instructions
 * proposed : uiLegacySetPlayerRosterPromptFlag  == uiLegacySetPlayerRosterPromptFlag_Metropolis 0x4a07f0
 * contract : (int playerIndex, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex and world-state dereference are unchecked on their active paths
 * evidence : first rising edge seeds 30 ticks; single-player mode conditionally shows 0x50024
 *            from world byte +0x18f and always hides 0x50023
 */
void uiLegacySetPlayerRosterPromptFlag_Metropolis(int playerIndex, int enabled)
{
    if (g_uiRadarHudActive_Metropolis == 0)
        return;
    if (enabled != 0 && g_uiLegacyRosterPrompt_Metropolis[playerIndex] == 0)
        g_uiLegacyRosterPromptTicks_Metropolis[playerIndex] = 30;
    g_uiLegacyRosterPrompt_Metropolis[playerIndex] = (unsigned char)enabled;
    if (g_uiPlayerCount_Metropolis[0] == 1) {
        vaWidgetSetFrameContainerFlags_Metropolis(
            0x50024, 1, enabled != 0 && g_uiWorldState_Metropolis[0x18f] != 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x50023, 1, 0);
    }
}

/* uiLegacyUpdatePlayerRosterHudVisibility_Metropolis  42 instructions
 * proposed : uiLegacyUpdatePlayerRosterHudVisibility  == uiLegacyUpdatePlayerRosterHudVisibility_Metropolis 0x4a0900
 * contract : (int playerIndex, int visibleFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked; show/hide receives retail sentinel -1
 * evidence : only state-1 radar handles react; either legacy request records frames, clears
 *            pending, and shows radar, while no request hides it
 */
void uiLegacyUpdatePlayerRosterHudVisibility_Metropolis(int playerIndex, int visibleFrames)
{
    void *handle = uiGetRadarHudHandle_Metropolis(playerIndex);
    if (uiGetMenuHandleState_Metropolis(handle) != 1)
        return;
    if (g_uiLegacyRosterSecondaryRequest_Metropolis[playerIndex] != 0 ||
        g_uiLegacyRosterPrimaryRequest_Metropolis[playerIndex] != 0) {
        g_uiLegacyRosterVisibleFrames_Metropolis[playerIndex] = visibleFrames;
        g_uiLegacyRosterPending_Metropolis[playerIndex] = 0;
        uiShowRadarHud_Metropolis(-1);
    } else {
        uiHideRadarHud_Metropolis(-1);
    }
}

/* uiHasPlayerRosterHudRequest_Metropolis  15 instructions
 * proposed : uiHasPlayerRosterHudRequest  == uiHasPlayerRosterHudRequest_Metropolis 0x4a3548
 * contract : (int playerIndex) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : ORs new-backend request bytes 0x248b68 and 0x248b70
 */
int uiHasPlayerRosterHudRequest_Metropolis(int playerIndex)
{
    return g_uiPlayerRosterPrimaryRequest_Metropolis[playerIndex] != 0 ||
           g_uiPlayerRosterSecondaryRequest_Metropolis[playerIndex] != 0;
}

/* uiSetPlayerRosterPromptFlag_Metropolis  23 instructions
 * proposed : uiSetPlayerRosterPromptFlag  == uiSetPlayerRosterPromptFlag_Metropolis 0x4a3588
 * contract : (int playerIndex, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked; inactive roster suppresses even the byte write
 * evidence : active path stores 0x248b60[player], then single-player mode hides widget 0x60038
 */
void uiSetPlayerRosterPromptFlag_Metropolis(int playerIndex, int enabled)
{
    if (g_uiPlayerRosterHudActive_Metropolis != 0) {
        g_uiPlayerRosterPrompt_Metropolis[playerIndex] = (unsigned char)enabled;
        if (g_uiPlayerCount_Metropolis[0] == 1)
            vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 0);
    }
}

/* uiRequestPlayerRosterVisibilityState_Metropolis  9 instructions
 * proposed : uiRequestPlayerRosterVisibilityState  == uiRequestPlayerRosterVisibilityState_Metropolis 0x53c460
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : changes only state 0 to state 1 in the four-word array at 0x246740
 */
void uiRequestPlayerRosterVisibilityState_Metropolis(int playerIndex)
{
    if (g_uiRosterVisibilityState_Metropolis[playerIndex] == 0)
        g_uiRosterVisibilityState_Metropolis[playerIndex] = 1;
}

/* uiTickPlayerRosterVisibilityState_Metropolis  73 instructions
 * proposed : uiTickPlayerRosterVisibilityState  == uiTickPlayerRosterVisibilityState_Metropolis 0x53c4a8
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all player, mission, and controller pointers are unchecked; timer may pass below zero
 * evidence : state 1 seeds the shared tick count and enters 2; state 2 decrements before dirty/input
 *            tests, advances to 3 only at exactly zero with input bit 0x10, otherwise clears
 */
void uiTickPlayerRosterVisibilityState_Metropolis(int playerIndex)
{
    unsigned char *mission = (unsigned char *)vaGetMissionDef_Metropolis(playerIndex);
    int *state = &g_uiRosterVisibilityState_Metropolis[playerIndex];
    int *ticks;
    unsigned char *controller;

    if (*state == 1) {
        g_uiRosterVisibilityTicks_Metropolis[playerIndex] =
            g_uiRosterVisibilityInitialTicks_Metropolis;
        *state = 2;
        return;
    }
    if (*state != 2)
        return;

    ticks = &g_uiRosterVisibilityTicks_Metropolis[playerIndex];
    *ticks -= 1;
    if (uiGetPlayerRosterSlotDirty_Metropolis(playerIndex) != 0) {
        uiClearPlayerRosterSlotDirty_Metropolis(playerIndex);
        uiClearPlayerRosterVisibilityState_Metropolis(playerIndex);
        return;
    }

    controller = *(unsigned char **)(mission + 0x2534);
    if (*ticks == 0) {
        if ((*(unsigned int *)(controller + 0x1c0) & 0x10) != 0) {
            *state += 1;
            return;
        }
    } else if ((*(unsigned int *)(controller + 0x1c0) & 0x10) != 0) {
        return;
    }
    *state = 0;
}

/* uiUseNewPlayerRosterBackend_Metropolis  16 instructions
 * proposed : uiUseNewPlayerRosterBackend  == uiUseNewPlayerRosterBackend_Metropolis 0x53c5d0
 * contract : () -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unsigned level-range test deliberately treats wraparound as outside
 * evidence : true for world mode +0x180 equal to 2, or unsigned level IDs 46 through 49
 */
int uiUseNewPlayerRosterBackend_Metropolis(void)
{
    if (g_uiWorldState_Metropolis != 0 && *(int *)(g_uiWorldState_Metropolis + 0x180) == 2)
        return 1;
    return (unsigned int)(g_uiLevelId_Metropolis - 46) < 4;
}

/* uiSetPlayerRosterPromptFlagCompat_Metropolis  20 instructions
 * proposed : uiSetPlayerRosterPromptFlagCompat  == uiSetPlayerRosterPromptFlagCompat_Metropolis 0x53c610
 * contract : (int playerIndex, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : backend choice is reevaluated on every call
 * evidence : dispatches unchanged arguments to new 0x4a3588 or legacy 0x4a07f0
 */
void uiSetPlayerRosterPromptFlagCompat_Metropolis(int playerIndex, int enabled)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiSetPlayerRosterPromptFlag_Metropolis(playerIndex, enabled);
    else
        uiLegacySetPlayerRosterPromptFlag_Metropolis(playerIndex, enabled);
}

/* uiSetPlayerRosterPrimaryFlagCompat_Metropolis  20 instructions
 * proposed : uiSetPlayerRosterPrimaryFlagCompat  == uiSetPlayerRosterPrimaryFlagCompat_Metropolis 0x53c660
 * contract : (int playerIndex, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : backend choice is reevaluated on every call
 * evidence : routes unchanged arguments to the matching primary-request byte setter
 */
void uiSetPlayerRosterPrimaryFlagCompat_Metropolis(int playerIndex, int enabled)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiSetPlayerRosterPrimaryFlag_Metropolis(playerIndex, enabled);
    else
        uiLegacySetPlayerRosterPrimaryFlag_Metropolis(playerIndex, enabled);
}

/* uiGetPlayerRosterSecondaryFlagCompat_Metropolis  17 instructions
 * proposed : uiGetPlayerRosterSecondaryFlagCompat  == uiGetPlayerRosterSecondaryFlagCompat_Metropolis 0x53c6b0
 * contract : (int playerIndex) -> unsigned byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked in the selected backend
 * evidence : returns new 0x248b70 or legacy 0x248a98 byte without boolean normalization
 */
int uiGetPlayerRosterSecondaryFlagCompat_Metropolis(int playerIndex)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        return uiGetPlayerRosterSecondaryFlag_Metropolis(playerIndex);
    return uiLegacyGetPlayerRosterSecondaryFlag_Metropolis(playerIndex);
}

/* uiSetPlayerRosterSecondaryFlagCompat_Metropolis  20 instructions
 * proposed : uiSetPlayerRosterSecondaryFlagCompat  == uiSetPlayerRosterSecondaryFlagCompat_Metropolis 0x53c6f8
 * contract : (int playerIndex, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : backend choice is reevaluated on every call
 * evidence : routes unchanged arguments to the matching secondary-request byte setter
 */
void uiSetPlayerRosterSecondaryFlagCompat_Metropolis(int playerIndex, int enabled)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiSetPlayerRosterSecondaryFlag_Metropolis(playerIndex, enabled);
    else
        uiLegacySetPlayerRosterSecondaryFlag_Metropolis(playerIndex, enabled);
}

/* uiHasPlayerRosterHudRequestCompat_Metropolis  17 instructions
 * proposed : uiHasPlayerRosterHudRequestCompat  == uiHasPlayerRosterHudRequestCompat_Metropolis 0x53c748
 * contract : (int playerIndex) -> int boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked in the selected backend
 * evidence : routes to the matching normalized OR of primary and secondary request bytes
 */
int uiHasPlayerRosterHudRequestCompat_Metropolis(int playerIndex)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        return uiHasPlayerRosterHudRequest_Metropolis(playerIndex);
    return uiLegacyHasPlayerRosterHudRequest_Metropolis(playerIndex);
}

/* uiUpdatePlayerRosterHudVisibilityCompat_Metropolis  20 instructions
 * proposed : uiUpdatePlayerRosterHudVisibilityCompat  == uiUpdatePlayerRosterHudVisibilityCompat_Metropolis 0x53c790
 * contract : (int playerIndex, int visibleFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selected backend retains its own unchecked player indexing and handle-state gate
 * evidence : dispatches unchanged arguments to new roster or legacy radar-backed visibility
 */
void uiUpdatePlayerRosterHudVisibilityCompat_Metropolis(int playerIndex, int visibleFrames)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiUpdatePlayerRosterHudVisibility_Metropolis(playerIndex, visibleFrames);
    else
        uiLegacyUpdatePlayerRosterHudVisibility_Metropolis(playerIndex, visibleFrames);
}
