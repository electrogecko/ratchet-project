/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiSetPlayerGroupRecordState5 */

/* Small HUD-facing adapters and selectors (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct UiPlayerGroupRecord_Metropolis {
    int state;
    int word04;
    int payload;
    unsigned char tail[16];
} UiPlayerGroupRecord_Metropolis;

extern unsigned char *g_guiMemoryMapBase_Metropolis; /* 0x242bd0 */
extern void *g_currentHudCanvas_Metropolis;           /* 0x241298 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned char *g_uiRadarObjectiveState_Metropolis; /* 0x34f4ec */
extern UiPlayerGroupRecord_Metropolis g_uiPlayerGroupRecords_Metropolis[]; /* 0x3a18a0 */
extern float angleAddWrapPi_Metropolis(float);
extern void guiMemoryMapUpdatePlayerHudBundles_Metropolis(void *);
extern void guiMemoryMapRenderMissionDefOverlay_Metropolis(void *);
extern void guiMemoryMapRenderPlayerHudBundle_Metropolis(void *,void *);
extern int guiTextWidgetHasVisibleAlpha_Metropolis(void *);
extern void *vaGetMissionDef_Metropolis(void);

/* uiDigitTextureForValue_Metropolis 3 instructions
 * proposed: uiDigitTextureForValue == TSV_symbol 0x49b2a8; contract: unchecked digit + 0xed1c
 * confidence: high; risks: values outside 0..9 resolve unrelated texture IDs
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */

/* uiSetPlayerGroupRecordState5_Metropolis 19 instructions
 * proposed: uiSetPlayerGroupRecordState5 == TSV_symbol 0x49b250
 * contract: ignore first argument; mission-def +0x2544 selects 28-byte record, storing state 5 and payload +8
 * confidence: high; risks: mission definition/index unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiSetPlayerGroupRecordState5_Metropolis(void *ignored,int payload)
{ int index=*(int *)((unsigned char *)vaGetMissionDef_Metropolis()+0x2544); (void)ignored; g_uiPlayerGroupRecords_Metropolis[index].state=5; g_uiPlayerGroupRecords_Metropolis[index].payload=payload; }