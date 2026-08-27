/* HUD exit callbacks: active flags and layer teardown (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_uiPlayerPercentHudActiveByGroup_Metropolis[]; /* 0x243738 */
extern unsigned char g_uiTeamStatusHudActive_Metropolis;             /* 0x24376c */
extern unsigned char g_uiPlayerStatusHudActiveByGroup_Metropolis[];  /* 0x2437a0 */
extern unsigned char g_uiRadarHudActive_Metropolis;                  /* 0x243a24 */
extern unsigned char g_uiRadarInsetHudActive_Metropolis;             /* 0x243a4c */
extern unsigned char g_uiPlayerRosterHudActive_Metropolis;           /* 0x243a64 */
extern unsigned char g_uiPlayerScoreHudActiveByGroup_Metropolis[];   /* 0x243aa8 */
extern unsigned char g_uiMatchTimerHudActive_Metropolis;             /* 0x243afd */

extern int uiGetActiveGroupIndex_Metropolis(void);
extern int vaClearLayerInActiveGroup_Metropolis(int layerIndex);

/* uiExitPlayerPercentHud_Metropolis  12 instructions
 * proposed : uiExitPlayerPercentHud  == uiExitPlayerPercentHud_Metropolis 0x49bde8
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : current group index is used directly as a byte-array index
 * evidence : clears the selected group's active byte at 0x243738 and active-group layer 7
 */
void uiExitPlayerPercentHud_Metropolis(void)
{
    g_uiPlayerPercentHudActiveByGroup_Metropolis[uiGetActiveGroupIndex_Metropolis()] = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(7);
}

/* uiExitTeamStatusHud_Metropolis  8 instructions
 * proposed : uiExitTeamStatusHud  == uiExitTeamStatusHud_Metropolis 0x49de38
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : clears byte 0x24376c in the clear-layer call's delay slot, then clears layer 25
 */
void uiExitTeamStatusHud_Metropolis(void)
{
    g_uiTeamStatusHudActive_Metropolis = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(25);
}

/* uiExitPlayerStatusHud_Metropolis  12 instructions
 * proposed : uiExitPlayerStatusHud  == uiExitPlayerStatusHud_Metropolis 0x49ed40
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : current group index is unchecked
 * evidence : clears the selected group's byte at 0x2437a0 and active-group layer 6
 */
void uiExitPlayerStatusHud_Metropolis(void)
{
    g_uiPlayerStatusHudActiveByGroup_Metropolis[uiGetActiveGroupIndex_Metropolis()] = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(6);
}

/* uiExitRadarHud_Metropolis  8 instructions
 * proposed : uiExitRadarHud  == uiExitRadarHud_Metropolis 0x4a2d28
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : clears byte 0x243a24 and active-group layer 23
 */
void uiExitRadarHud_Metropolis(void)
{
    g_uiRadarHudActive_Metropolis = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(23);
}

/* uiExitRadarInsetHud_Metropolis  8 instructions
 * proposed : uiExitRadarInsetHud  == uiExitRadarInsetHud_Metropolis 0x4a33b8
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : clears byte 0x243a4c and active-group layer 25
 */
void uiExitRadarInsetHud_Metropolis(void)
{
    g_uiRadarInsetHudActive_Metropolis = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(25);
}

/* uiExitPlayerRosterHud_Metropolis  8 instructions
 * proposed : uiExitPlayerRosterHud  == uiExitPlayerRosterHud_Metropolis 0x4a4960
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : clears byte 0x243a64 and active-group layer 24
 */
void uiExitPlayerRosterHud_Metropolis(void)
{
    g_uiPlayerRosterHudActive_Metropolis = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(24);
}

/* uiExitPlayerScoreStatusHud_Metropolis  12 instructions
 * proposed : uiExitPlayerScoreStatusHud  == uiExitPlayerScoreStatusHud_Metropolis 0x4a6510
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : current group index is unchecked
 * evidence : clears the selected group's byte at 0x243aa8 and active-group layer 21
 */
void uiExitPlayerScoreStatusHud_Metropolis(void)
{
    g_uiPlayerScoreHudActiveByGroup_Metropolis[uiGetActiveGroupIndex_Metropolis()] = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(21);
}

/* uiExitMatchTimerHud_Metropolis  8 instructions
 * proposed : uiExitMatchTimerHud  == uiExitMatchTimerHud_Metropolis 0x4a71a0
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : clears byte 0x243afd and active-group layer 22
 */
void uiExitMatchTimerHud_Metropolis(void)
{
    g_uiMatchTimerHudActive_Metropolis = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(22);
}
