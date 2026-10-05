/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiTryOpenPlayerPauseRootMenu */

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

/* uiTryOpenPlayerPauseRootMenu_Metropolis 27 instructions
 * proposed: uiTryOpenPlayerPauseRootMenu == TSV_symbol 0x4a8c38
 * contract: only inactive player with root handle state 0 is activated, selected, and queued
 * confidence: high; risks: selection/queue results ignored and prior active group is not restored
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiTryOpenPlayerPauseRootMenu_Metropolis(int player)
{ void *h; if(uiGetPlayerActiveFlag_Metropolis(player)) return 0; h=uiGetPlayerPauseRootMenuHandle_Metropolis(player); if(uiGetMenuHandleState_Metropolis(h)!=0) return 0; uiSetPlayerActiveFlag_Metropolis(player,1); uiSelectActiveGroup_Metropolis(player); uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerPauseRootMenuHandle_Metropolis(player)); return 1; }