/* Pause-root choice visibility, highlight, and exit helpers (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int *g_uiPlayerCountPtr_Metropolis; /* 0x2412a0 */
extern int uiGetActiveGroupIndex_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int);
extern void playerSoundSilencePatternGroup_Metropolis(int,void *);
extern void padPollControllerAndUpdate_Metropolis(void *);
extern void playerSoundClearQueuedPatternGroup_Metropolis(void *);
extern void uiSetPlayerGroupRecordState5_Metropolis(void *,int);
extern void uiSetPlayerActiveFlag_Metropolis(int,int);
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int);
extern void uiResetMenuHandleState_Metropolis(void *);
extern void levelRequestBlockingReload_Metropolis(int,int);
extern int vaWidgetSetScale_Metropolis(int,float,float);
extern int vaWidgetSetPosition_Metropolis(int,float,float);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int,int,int);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern int uiGetPreloadedImageMenuSelection_Metropolis(void *);
extern void vaClearLayerInActiveGroup_Metropolis(int);
extern void uiExitPlayerPauseOptionsNoop_Metropolis(void);
extern void assetPumpTransfersUntilIdle_Metropolis(int);
extern void uiResetPauseMenuReturnGate_Metropolis(void);

extern int g_pauseModeSelectOverride_Metropolis; /* 0x1a5fc4 */
extern int g_pauseModeSelectIndex_Metropolis;    /* 0x1a5ec8 */
extern int g_pauseNextLevelMode_Metropolis;      /* 0x2415c0 */
extern int g_uiBracketStyle_Metropolis;          /* 0x242a94 */
extern int g_pauseRootChoiceWidgetRows_Metropolis[24]; /* 0x3b78f8, widget IDs every fourth word */
extern unsigned char g_pauseRootConfirmMode_Metropolis[4]; /* 0x243ba0 */
extern int g_pauseOptionsSelection_Metropolis[4]; /* 0x243cc0 */
extern float g_pauseHighlight2BaseY_Metropolis;  /* 0x243bc8 */
extern float g_pauseHighlight2ScaleY_Metropolis;/* 0x243bcc */
extern float g_pauseHighlight2ScaleX_Metropolis;/* 0x243bd0 */
extern float g_pauseHighlight2StepY_Metropolis; /* 0x243bd4 */
extern float g_pauseHighlight2X_Metropolis;     /* 0x243bd8 */
extern float g_pauseHighlight3BaseY_Metropolis; /* 0x243bb4 */
extern float g_pauseHighlight3ScaleY_Metropolis;/* 0x243bb8 */
extern float g_pauseHighlight3ScaleX_Metropolis;/* 0x243bbc */
extern float g_pauseHighlight3StepY_Metropolis; /* 0x243bc0 */
extern float g_pauseHighlight3X_Metropolis;     /* 0x243bc4 */

/* uiExitPlayerPauseRootToModeSelect_Metropolis 69 instructions
 * proposed: uiExitPlayerPauseRootToModeSelect == TSV_symbol 0x4a8160
 * contract: silence/reset every player input context, close the active pause root, choose the next mode, and request blocking level 0x27
 * confidence: high; risks: player count, mission definitions, and contexts are trusted; no prior active group is restored
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiExitPlayerPauseRootToModeSelect_Metropolis(void)
{
    int i,player; unsigned char *mission,*context;
    for(i=0;i<*g_uiPlayerCountPtr_Metropolis;i++) { mission=vaGetMissionDef_Metropolis(i); context=*(unsigned char **)(mission+0x2534); playerSoundSilencePatternGroup_Metropolis(0,context); context[0x188]=0; context[0x189]=0; padPollControllerAndUpdate_Metropolis(context); playerSoundClearQueuedPatternGroup_Metropolis(context); }
    player=uiGetActiveGroupIndex_Metropolis(); uiSetPlayerGroupRecordState5_Metropolis((void *)player,10);
    player=uiGetActiveGroupIndex_Metropolis(); uiSetPlayerActiveFlag_Metropolis(player,0);
    player=uiGetActiveGroupIndex_Metropolis(); uiResetMenuHandleState_Metropolis(uiGetPlayerPauseRootMenuHandle_Metropolis(player));
    if(g_pauseModeSelectOverride_Metropolis)g_pauseNextLevelMode_Metropolis=5;
    else g_pauseNextLevelMode_Metropolis=(g_pauseModeSelectIndex_Metropolis==-1)?9:6;
    g_uiBracketStyle_Metropolis=0; levelRequestBlockingReload_Metropolis(0x27,1);
}

/* uiApplyPlayerPauseHighlightLayout_Metropolis 61 instructions
 * proposed: uiApplyPlayerPauseHighlightLayout == TSV_symbol 0x4a8568
 * contract: size and place highlight 0xd0028 using solo/two/three-plus layouts and active-group vertical stride
 * confidence: high; risks: player counts above three share the three-player layout and active group is unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiApplyPlayerPauseHighlightLayout_Metropolis(void)
{
    int n=*g_uiPlayerCountPtr_Metropolis,group; float sx=.45f,sy=.05f,x=.502f,baseY=.43f,stepY=.077f;
    if(n>1) { baseY=g_pauseHighlight2BaseY_Metropolis; sy=g_pauseHighlight2ScaleY_Metropolis; sx=g_pauseHighlight2ScaleX_Metropolis; stepY=g_pauseHighlight2StepY_Metropolis; x=g_pauseHighlight2X_Metropolis; }
    if(n>2) { baseY=g_pauseHighlight3BaseY_Metropolis; sy=g_pauseHighlight3ScaleY_Metropolis; sx=g_pauseHighlight3ScaleX_Metropolis; stepY=g_pauseHighlight3StepY_Metropolis; x=g_pauseHighlight3X_Metropolis; }
    vaWidgetSetScale_Metropolis(0xd0028,sx,sy); group=uiGetActiveGroupIndex_Metropolis(); vaWidgetSetPosition_Metropolis(0xd0028,x,baseY+(float)group*stepY);
}

static void pauseRootSetChoiceMode(int confirm)
{
    int i,id,confirmChoice; g_pauseRootConfirmMode_Metropolis[uiGetActiveGroupIndex_Metropolis()]=(unsigned char)confirm;
    for(i=0;i<6;i++) { id=g_pauseRootChoiceWidgetRows_Metropolis[i*4]; confirmChoice=(unsigned)(id-0xd0013)<3; vaWidgetSetFrameContainerFlags_Metropolis(id,1,confirm?confirmChoice:!confirmChoice); }
    vaWidgetSetFrameContainerFlags_Metropolis(0xd0028,1,!confirm);
}

/* uiShowPlayerPauseConfirmChoices_Metropolis 41 instructions
 * proposed: uiShowPlayerPauseConfirmChoices == TSV_symbol 0x4a8660
 * contract: mark confirm mode, show only choice IDs 0xd0013..15, and hide the highlight
 * confidence: high; risks: six sparse table IDs are trusted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiShowPlayerPauseConfirmChoices_Metropolis(void) { pauseRootSetChoiceMode(1); }

/* uiShowPlayerPauseMainChoices_Metropolis 41 instructions
 * proposed: uiShowPlayerPauseMainChoices == TSV_symbol 0x4a8708
 * contract: clear confirm mode, hide IDs 0xd0013..15, show all other main choices, and reveal the highlight
 * confidence: high; risks: six sparse table IDs are trusted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiShowPlayerPauseMainChoices_Metropolis(void) { pauseRootSetChoiceMode(0); }

/* uiExitPlayerPauseOptionsMenu_Metropolis 31 instructions
 * proposed: uiExitPlayerPauseOptionsMenu == TSV_symbol 0x4aade8
 * contract: save the preloaded-menu selection, clear layers 0x10/0x11/0x14, drain transfers, and reset the return gate
 * confidence: high; risks: active player and preloaded source are unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiExitPlayerPauseOptionsMenu_Metropolis(void)
{
    int player=uiGetActiveGroupIndex_Metropolis(); void *source=vaGetPreLoadedImageBufferSource_Metropolis(uiGetActiveGroupIndex_Metropolis());
    g_pauseOptionsSelection_Metropolis[player]=uiGetPreloadedImageMenuSelection_Metropolis(source);
    vaClearLayerInActiveGroup_Metropolis(0x10); vaClearLayerInActiveGroup_Metropolis(0x11); vaClearLayerInActiveGroup_Metropolis(0x14);
    uiExitPlayerPauseOptionsNoop_Metropolis(); assetPumpTransfersUntilIdle_Metropolis(1); uiResetPauseMenuReturnGate_Metropolis();
}
