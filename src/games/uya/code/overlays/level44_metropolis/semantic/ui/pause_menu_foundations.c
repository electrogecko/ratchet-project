/* Pause and preloaded-image menu foundations (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <string.h>

extern unsigned char g_uiPlayerPauseMenuScratch_Metropolis[4][0x200]; /* 0x2b2630 */
extern void vaClearLayerInActiveGroup_Metropolis(int);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int);
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int);
extern void *uiGetPlayerPauseControlsMenuHandle_Metropolis(int);
extern void *uiGetPlayerPauseVisualMenuHandle_Metropolis(int);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(void *);
extern void uiResetMenuHandleState_Metropolis(void *);
extern void soundPlayGlobalDefinition_Metropolis(int,int,void *);

/* uiPreloadedImageMenuScrollTickWidgetId_Metropolis 4 instructions
 * proposed: uiPreloadedImageMenuScrollTickWidgetId == TSV_symbol 0x4ac698
 * contract: ignore source and return 0x4f0048 + unchecked tick index
 * confidence: high; risks: arithmetic may leave the reserved ID range
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiPreloadedImageMenuScrollTickWidgetId_Metropolis(void *source,int tick)
{ (void)source; return 0x4f0048+tick; }

/* uiPreloadedImageMenuRowContainerId_Metropolis 4 instructions
 * proposed: uiPreloadedImageMenuRowContainerId == TSV_symbol 0x4ac6a8
 * contract: ignore source and return 0x4f00a9 + unchecked row index
 * confidence: high; risks: arithmetic is unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiPreloadedImageMenuRowContainerId_Metropolis(void *source,int row)
{ (void)source; return 0x4f00a9+row; }

/* uiGetPlayerPauseMenuScratch_Metropolis 5 instructions
 * proposed: uiGetPlayerPauseMenuScratch == TSV_symbol 0x4a80a0
 * contract: return 0x200-byte-stride record for unchecked player index
 * confidence: high; risks: indices outside 0..3 escape the declared array
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *uiGetPlayerPauseMenuScratch_Metropolis(int player)
{ return g_uiPlayerPauseMenuScratch_Metropolis[player]; }

/* uiClearPlayerPauseMenuScratch_Metropolis 12 instructions
 * proposed: uiClearPlayerPauseMenuScratch == TSV_symbol 0x4a8070
 * contract: zero exactly the selected 0x200-byte scratch record
 * confidence: high; risks: player index unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiClearPlayerPauseMenuScratch_Metropolis(int player)
{ memset(g_uiPlayerPauseMenuScratch_Metropolis[player],0,0x200); }

/* uiGetPreloadedImageMenuCellString_Metropolis 8 instructions
 * proposed: uiGetPreloadedImageMenuCellString == TSV_symbol 0x4ac658
 * contract: base +0xb0 plus `(rows*column+row)*0x24`
 * confidence: high; risks: source dimensions and indices unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *uiGetPreloadedImageMenuCellString_Metropolis(void *source,int row,int column)
{ unsigned char *s=(unsigned char *)source; return *(unsigned char **)(s+0xb0)+(*(int *)(s+0x14)*column+row)*0x24; }

/* uiPreloadedImageMenuTextWidgetId_Metropolis 8 instructions
 * proposed: uiPreloadedImageMenuTextWidgetId == TSV_symbol 0x4ac678
 * contract: 0x4f0000 + visibleRow + column*rows*visibleRows
 * confidence: high; risks: dimensions and indices unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiPreloadedImageMenuTextWidgetId_Metropolis(void *source,int column,int visibleRow)
{ unsigned char *s=(unsigned char *)source; return 0x4f0000+visibleRow+column**(int *)(s+0x14)**(int *)(s+0x10); }

/* uiClampPreloadedImageMenuBaseRow_Metropolis 8 instructions
 * proposed: uiClampPreloadedImageMenuBaseRow == TSV_symbol 0x4ace50
 * contract: when base row +4 is at/above row count +0xc, replace it with count-1
 * confidence: high; risks: zero count produces -1 and negative base rows are preserved
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiClampPreloadedImageMenuBaseRow_Metropolis(void *source)
{
    unsigned char *s = (unsigned char *)source;
    int count = *(int *)(s + 0x0c);
    int baseRow = *(int *)(s + 0x04);
    if (baseRow >= count) {
        baseRow = count - 1;
        *(int *)(s + 0x04) = baseRow;
    }
}

/* uiDestroyPreloadedImageMenuWidgets_Metropolis 14 instructions
 * proposed: uiDestroyPreloadedImageMenuWidgets == TSV_symbol 0x4ac730
 * contract: if active byte is nonzero, clear it, clear configured active-group layer, return true
 * confidence: high; risks: layer ID unchecked; inactive sources do nothing
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiDestroyPreloadedImageMenuWidgets_Metropolis(void *source)
{ unsigned char *s=(unsigned char *)source; int was=s[0]!=0; if (was) { s[0]=0; vaClearLayerInActiveGroup_Metropolis(*(int *)(s+0x18)); } return was; }

/* uiSetPreloadedImageMenuColumnState_Metropolis 30 instructions
 * proposed: uiSetPreloadedImageMenuColumnState == TSV_symbol 0x4ac6b8
 * contract: write state to +0x20 of every 0x24-byte cell in the unchecked column
 * confidence: high; risks: row count/base/column unchecked and live row count re-read each trip
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiSetPreloadedImageMenuColumnState_Metropolis(void *source,int column,int state)
{ unsigned char *s=(unsigned char *)source; int row=0; while (row<*(int *)(s+0x14)) { *(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,row,column)+0x20)=state; ++row; } }

/* uiOpenPlayerPauseOptionsMenu_Metropolis 17 instructions
 * proposed: uiOpenPlayerPauseOptionsMenu == TSV_symbol 0x4a8118
 * contract: queue current player's options handle, then reset current player's root handle
 * confidence: high; risks: active group is sampled twice and may theoretically change
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiOpenPlayerPauseOptionsMenu_Metropolis(void)
{ int p=uiGetActiveGroupIndex_Metropolis(); uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(p)); p=uiGetActiveGroupIndex_Metropolis(); uiResetMenuHandleState_Metropolis(uiGetPlayerPauseRootMenuHandle_Metropolis(p)); }

/* uiOpenPlayerPauseControlsMenu_Metropolis 21 instructions
 * proposed: uiOpenPlayerPauseControlsMenu == TSV_symbol 0x4aba38
 * contract: play definition 4, queue controls handle, reset options handle; active group sampled twice
 * confidence: high; risks: handle results unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiOpenPlayerPauseControlsMenu_Metropolis(void)
{ int p; soundPlayGlobalDefinition_Metropolis(4,0,0); p=uiGetActiveGroupIndex_Metropolis(); uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPlayerPauseControlsMenuHandle_Metropolis(p)); p=uiGetActiveGroupIndex_Metropolis(); uiResetMenuHandleState_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(p)); }

/* uiOpenPlayerPauseVisualMenu_Metropolis 21 instructions
 * proposed: uiOpenPlayerPauseVisualMenu == TSV_symbol 0x4aba90
 * contract: play definition 4, queue visual handle, reset options handle; active group sampled twice
 * confidence: high; risks: handle results unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiOpenPlayerPauseVisualMenu_Metropolis(void)
{ int p; soundPlayGlobalDefinition_Metropolis(4,0,0); p=uiGetActiveGroupIndex_Metropolis(); uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPlayerPauseVisualMenuHandle_Metropolis(p)); p=uiGetActiveGroupIndex_Metropolis(); uiResetMenuHandleState_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(p)); }
