/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiSetMissionDefGroupFlagAndClearPendingSelection */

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

/* uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis 13 instructions
 * proposed: uiSetMissionDefGroupFlagAndClearPendingSelection == TSV_symbol 0x4dfd90
 * contract: ignore group argument, truncate flag to mission-def byte +0x2518, clear pending selection when original flag nonzero
 * confidence: high; risks: mission definition unchecked; values above 255 can store zero yet still clear pending selection
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int group,int flag)
{ unsigned char *m=(unsigned char *)vaGetMissionDef_Metropolis(); (void)group; m[0x2518]=(unsigned char)flag; if(flag) levelStreamClearPendingUiSelection_Metropolis(); }

