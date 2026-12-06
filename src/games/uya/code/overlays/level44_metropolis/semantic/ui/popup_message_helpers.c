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
int uiMsgFindEntryIndex_Metropolis(int messageId)
{ int i; for(i=0;i<g_uiMsgEntryCount_Metropolis;i++) if (*(int *)(g_uiMsgEntryTable_Metropolis+i*0x10+4)==messageId) return i; return -1; }

/* uiMsgResolveLocalizedId_Metropolis 21 instructions
 * proposed: uiMsgResolveLocalizedId == TSV_symbol 0x45b9c8
 * contract: read alternate halfword +0xc from found entry; use it only when positive and settings byte +0x550 nonzero
 * confidence: high; risks: missing ID (-1) still reads table-4 exactly as retail does
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
short uiMsgResolveLocalizedId_Metropolis(short messageId)
{ int i=uiMsgFindEntryIndex_Metropolis(messageId); short alternate=*(short *)(g_uiMsgEntryTable_Metropolis+i*0x10+0xc); return (alternate>0 && g_gameSettings_Metropolis[0x550]) ? alternate : messageId; }

/* uiShowPopupMessage_Metropolis 22 instructions
 * proposed: uiShowPopupMessage == TSV_symbol 0x47f850
 * contract: select font 1, resolve message string, forward duration/mode and player index
 * confidence: high; risks: null string and parameter validation belong to VA popup
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiShowPopupMessage_Metropolis(int messageId,int durationOrMode,int playerIndex)
{ vaFontSet_Metropolis(1); vaUIShowPopup_Metropolis(vaUiMsgStringFunc_Metropolis(messageId),durationOrMode,playerIndex); }

/* uiMsgRememberRecentId_Metropolis 52 instructions
 * proposed: uiMsgRememberRecentId == TSV_symbol 0x45cc00
 * contract: remove an existing occurrence by shifting left, then append ID at the current tail
 * confidence: high; risks: count/capacity unchecked; absent IDs append without eviction
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiMsgRememberRecentId_Metropolis(short messageId)
{
    int i=0,last;
    while (i<g_uiRecentMessageCount_Metropolis && g_uiRecentMessageIds_Metropolis[i]!=messageId) ++i;
    last=g_uiRecentMessageCount_Metropolis-1;
    if (i<g_uiRecentMessageCount_Metropolis) {
        while (i<last) { g_uiRecentMessageIds_Metropolis[i]=g_uiRecentMessageIds_Metropolis[i+1]; ++i; }
        --g_uiRecentMessageCount_Metropolis;
        g_uiRecentMessageIds_Metropolis[i]=0;
    }
    g_uiRecentMessageIds_Metropolis[g_uiRecentMessageCount_Metropolis++]=messageId;
}

/* uiMsgStorePopupSlotRecord_Metropolis 29 instructions
 * proposed: uiMsgStorePopupSlotRecord == TSV_symbol 0x47fdc0
 * contract: matching live record/state/+0x14/+0x18/+4 refreshes payload and returns 2; empty record initializes and returns 1; collision returns 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks: slot index unchecked; fifth integer argument is intentionally ignored; matching metadata at +0x14/+0x18 is read but never initialized here
 * evidence: objdump consumes a0..a3,t1,t2, never t0, and stores handler payload +8 before delay-slot state/key stores
 */
int uiMsgStorePopupSlotRecord_Metropolis(
    int slot,int state,int word04,int payload,int ignored,int match14,int match18)
{
    unsigned char *r=g_uiPopupSlotRecords_Metropolis[slot];
    int old=*(int *)(r+0);
    (void)ignored;
    if (old==state && *(int *)(r+0x14)==match14 && *(int *)(r+0x18)==match18 && *(int *)(r+4)==word04) {
        *(int *)(r+8)=payload;
        *(int *)(r+4)=word04;
        return 2;
    }
    if (old==0) {
        *(int *)(r+4)=word04;
        *(int *)(r+8)=payload;
        *(int *)(r+0)=state;
        return 1;
    }
    return 0;
}
