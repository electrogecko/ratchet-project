/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiShowPopupMessage */

/* Popup-message lookup and recent-ID helpers (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_uiMsgEntryCount_Metropolis;       /* 0x3b620c */
extern unsigned char *g_uiMsgEntryTable_Metropolis; /* 0x248340 */
extern unsigned char *g_gameSettings_Metropolis;   /* 0x2412e4 */
extern short g_uiRecentMessageIds_Metropolis[];    /* 0x2016d8 */
extern int g_uiRecentMessageCount_Metropolis;      /* 0x241598 */
extern void vaFontSet_Metropolis(int);
extern const char *vaUiMsgStringFunc_Metropolis(int);
extern void vaUIShowPopup_Metropolis(const char *,int,int);
extern unsigned char g_uiPopupSlotRecords_Metropolis[][0x1c]; /* 0x3a18a0 */

/* uiMsgFindEntryIndex_Metropolis 27 instructions
 * proposed: uiMsgFindEntryIndex == TSV_symbol 0x45b918
 * contract: linear search count 0x10-byte entries by message ID at +4, return first index or -1
 * confidence: high; risks: table/count unchecked and concurrent changes are not handled
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */

/* uiShowPopupMessage_Metropolis 22 instructions
 * proposed: uiShowPopupMessage == TSV_symbol 0x47f850
 * contract: select font 1, resolve message string, forward duration/mode and player index
 * confidence: high; risks: null string and parameter validation belong to VA popup
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiShowPopupMessage_Metropolis(int messageId,int durationOrMode,int playerIndex)
{ vaFontSet_Metropolis(1); vaUIShowPopup_Metropolis(vaUiMsgStringFunc_Metropolis(messageId),durationOrMode,playerIndex); }