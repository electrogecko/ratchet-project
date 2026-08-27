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
int uiDigitTextureForValue_Metropolis(int digit)
{
    int texture = 0xed1c;
    texture += digit;
    return texture;
}

/* uiRadarGetMobyMapRotation_Metropolis 8 instructions
 * proposed: uiRadarGetMobyMapRotation == TSV_symbol 0x4a19e0; contract: wrap moby rotation-Z at +0xf8
 * confidence: high; risks: moby unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
float uiRadarGetMobyMapRotation_Metropolis(void *moby)
{ return angleAddWrapPi_Metropolis(*(float *)((unsigned char *)moby+0xf8)); }

/* uiScoreStatusGetMobyMapRotation_Metropolis 10 instructions
 * proposed: uiScoreStatusGetMobyMapRotation == TSV_symbol 0x4a5508; contract: same wrapped rotation-Z adapter
 * confidence: high; risks: moby unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
float uiScoreStatusGetMobyMapRotation_Metropolis(void *moby)
{ return angleAddWrapPi_Metropolis(*(float *)((unsigned char *)moby+0xf8)); }

/* uiRadarGetMobyIndexMapRotation_Metropolis 12 instructions
 * proposed: uiRadarGetMobyIndexMapRotation == TSV_symbol 0x4a1a00
 * contract: negative index returns 0; otherwise resolve 0x100-byte moby record and wrap rotation
 * confidence: high; risks: nonnegative upper bound unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
float uiRadarGetMobyIndexMapRotation_Metropolis(int index)
{ return index<0 ? 0.0f : uiRadarGetMobyMapRotation_Metropolis(vaBEGIN_MOBY_PTR_Metropolis+index*0x100); }

/* uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis 13 instructions
 * proposed: uiRadarSelectDefaultObjectiveSlotForPlayer == TSV_symbol 0x4a18c8
 * contract: slot 0 for team matching +0x88, or team zero unless +0x8c matches; otherwise slot 1
 * confidence: high; risks: player/objective pointers unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(void *player)
{ int team=*(int *)((unsigned char *)player+0x2548); if (*(int *)(g_uiRadarObjectiveState_Metropolis+0x88)==team) return 0; if (*(int *)(g_uiRadarObjectiveState_Metropolis+0x8c)!=team && team==0) return 0; return 1; }

/* uiUpdateHudMemoryMapBundles_Metropolis 12 instructions
 * proposed: uiUpdateHudMemoryMapBundles == TSV_symbol 0x469530; contract: base-gated GUI update at base+0x1fca8
 * confidence: high; risks: GUI callback belongs to Task 18 and is read-only evidence here
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiUpdateHudMemoryMapBundles_Metropolis(void)
{ if (g_guiMemoryMapBase_Metropolis) guiMemoryMapUpdatePlayerHudBundles_Metropolis(g_guiMemoryMapBase_Metropolis+0x1fca8); }

/* uiRenderMissionDefOverlay_Metropolis 12 instructions
 * proposed: uiRenderMissionDefOverlay == TSV_symbol 0x469560; contract: base-gated GUI mission overlay render
 * confidence: high; risks: GUI callback owns rendering state
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRenderMissionDefOverlay_Metropolis(void)
{ if (g_guiMemoryMapBase_Metropolis) guiMemoryMapRenderMissionDefOverlay_Metropolis(g_guiMemoryMapBase_Metropolis+0x1fca8); }

/* uiRenderPlayerHudBundle_Metropolis 14 instructions
 * proposed: uiRenderPlayerHudBundle == TSV_symbol 0x469348; contract: base-gated GUI player render with current canvas
 * confidence: high; risks: both pointers unchecked after base guard
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRenderPlayerHudBundle_Metropolis(void)
{ if (g_guiMemoryMapBase_Metropolis) guiMemoryMapRenderPlayerHudBundle_Metropolis(g_guiMemoryMapBase_Metropolis+0x1fca8,g_currentHudCanvas_Metropolis); }

/* uiHudTextWidgetHasVisibleAlpha_Metropolis 15 instructions
 * proposed: uiHudTextWidgetHasVisibleAlpha == TSV_symbol 0x4695d8; contract: false without GUI base, else delegate at +0x1fca8
 * confidence: high; risks: GUI callback contract external
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiHudTextWidgetHasVisibleAlpha_Metropolis(void *ignored)
{ (void)ignored; return g_guiMemoryMapBase_Metropolis ? guiTextWidgetHasVisibleAlpha_Metropolis(g_guiMemoryMapBase_Metropolis+0x1fca8) : 0; }

/* uiSetPlayerGroupRecordState5_Metropolis 19 instructions
 * proposed: uiSetPlayerGroupRecordState5 == TSV_symbol 0x49b250
 * contract: ignore first argument; mission-def +0x2544 selects 28-byte record, storing state 5 and payload +8
 * confidence: high; risks: mission definition/index unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiSetPlayerGroupRecordState5_Metropolis(void *ignored,int payload)
{ int index=*(int *)((unsigned char *)vaGetMissionDef_Metropolis()+0x2544); (void)ignored; g_uiPlayerGroupRecords_Metropolis[index].state=5; g_uiPlayerGroupRecords_Metropolis[index].payload=payload; }
