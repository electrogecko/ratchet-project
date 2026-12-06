/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiCancelPlayerPauseRootMenu */

/* Player pause activation and mission/group state foundations (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_uiPlayerGroupHandleSlots_Metropolis[5]; /* 0x248860 */
extern int g_uiPlayerGroupHandlesInitialized_Metropolis; /* 0x248874 */
extern void uiClearGroupHandlePointer_Metropolis(void *);
extern void *vaGetMissionDef_Metropolis(void);
extern void levelStreamClearPendingUiSelection_Metropolis(void);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiSetPlayerGroupRecordState5_Metropolis(void *,int);
extern void uiSetPlayerActiveFlag_Metropolis(int,int);
extern int uiGetPlayerActiveFlag_Metropolis(int);
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int);
extern int uiGetMenuHandleState_Metropolis(void *);
extern void uiResetMenuHandleState_Metropolis(void *);
extern int uiSelectActiveGroup_Metropolis(int);
extern void uiQueueHandleInActiveGroup_Metropolis(void *);

/* uiGetPlayerGroupHandle_Metropolis 32 instructions
 * proposed: uiGetPlayerGroupHandle == TSV_symbol 0x49ac50
 * contract: lazily clear five handle slots, then return address of unchecked player slot (not its pointer value)
 * confidence: high; risks: unsynchronized initialization and unchecked index
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */

/* uiCancelPlayerPauseRootMenu_Metropolis 23 instructions
 * proposed: uiCancelPlayerPauseRootMenu == TSV_symbol 0x4a80b8
 * contract: current group record state 5/payload 10, mission flag 0, active false, root handle reset
 * confidence: high; risks: active-group result and handle unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiCancelPlayerPauseRootMenu_Metropolis(void)
{ int p=uiGetActiveGroupIndex_Metropolis(); uiSetPlayerGroupRecordState5_Metropolis((void *)p,10); uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(p,0); uiSetPlayerActiveFlag_Metropolis(p,0); uiResetMenuHandleState_Metropolis(uiGetPlayerPauseRootMenuHandle_Metropolis(p)); }