/* HUD memory-map callback pipeline (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef unsigned long long (*UiHudGateFn)(void);
typedef void (*UiHudVoidFn)(void);

extern unsigned char *g_guiMemoryMapBase_Metropolis; /* 0x242bd0 */
extern int g_uiHudCallbacksSuppressed_Metropolis;    /* 0x248398 */
extern int *g_activePlayerCount_Metropolis;          /* 0x2412a0 */
extern int g_currentModeClass_Metropolis;            /* 0x2412a8 */
extern unsigned int g_projectionScalar_Metropolis;   /* 0x259a30 */
extern void guiMemoryMapUpdatePlayerHudBundle_Metropolis(void *,int);
extern void renderTickModeOverlayFadePulse_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void uiRenderPlayerHudBundle_Metropolis(void);
extern unsigned char *g_uiHudMemoryArena_Metropolis; /* 0x25b9c4 */
extern unsigned int g_uiHudResetWords_Metropolis[12]; /* 0x225aa0..0x225acc */
extern int g_currentLevelId_Metropolis;               /* 0x24145c */
extern unsigned char g_uiLevel501RenderCallback_Metropolis[]; /* code 0x469528 */
extern unsigned char g_uiLevel501UpdateCallback_Metropolis[]; /* code 0x469658 */
extern void uiApplyWideLayoutScaleMode_Metropolis(void);
extern void *cppPlacementNewReturnBlock_Metropolis(int,void *);
extern void *guiMemoryMapInit_Metropolis(void *,int);
extern void uiRenderMissionDefOverlay_Metropolis(void);
extern void uiUpdateHudMemoryMapBundles_Metropolis(void);

static UiHudGateFn uiHudGateAt_Metropolis(unsigned char *base,int offset)
{ return *(UiHudGateFn *)(base+offset); }

/* uiRegisterHudCallbackSlot_Metropolis 18 instructions
 * proposed: uiRegisterHudCallbackSlot == TSV_symbol 0x469060
 * contract: with live memory map and unsigned slot <3, store update word at +0x24de0 and render word at +0x24de4
 * confidence: high; risks: callbackOrArg naming is misleading—the first word is invoked as the update callback
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiRegisterHudCallbackSlot_Metropolis(void *updateCallback,void *renderCallback,int slot)
{ unsigned char *b=g_guiMemoryMapBase_Metropolis; if(!b || (unsigned int)slot>=3) return 0; *(void **)(b+0x24de0+slot*8)=updateCallback; *(void **)(b+0x24de4+slot*8)=renderCallback; return 1; }

/* uiUpdatePlayerHudBundles_Metropolis 31 instructions
 * proposed: uiUpdatePlayerHudBundles == TSV_symbol 0x4690e0
 * contract: base-gated iteration from player zero to live `*count-1`
 * confidence: high; risks: count pointer/base unchecked after guard and callback may mutate count
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiUpdatePlayerHudBundles_Metropolis(void)
{ unsigned char *b=g_guiMemoryMapBase_Metropolis; int i=0; if(!b) return; while(i<*g_activePlayerCount_Metropolis){ guiMemoryMapUpdatePlayerHudBundle_Metropolis(b+0x1fca8,i); ++i; } }

/* uiRunHudUpdateCallbacks_Metropolis 86 instructions
 * proposed: uiRunHudUpdateCallbacks == TSV_symbol 0x4691f0
 * contract: suppression/base/master gate, four primary update callbacks, three secondary updates, then fallback update+player bundles only if all return zero
 * confidence: high; risks: callback words unchecked and OR preserves full 64-bit returns
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRunHudUpdateCallbacks_Metropolis(void)
{
    unsigned char *b=g_guiMemoryMapBase_Metropolis; unsigned long long any=0; int i;
    if(g_uiHudCallbacksSuppressed_Metropolis || !b) return;
    if(uiHudGateAt_Metropolis(b,0x24db8) && uiHudGateAt_Metropolis(b,0x24db8)()) return;
    for(i=0;i<4;i++) if(uiHudGateAt_Metropolis(b,0x24dc0+i*8)) any|=uiHudGateAt_Metropolis(b,0x24dc0+i*8)();
    if(any) return;
    for(i=0;i<3;i++) if(uiHudGateAt_Metropolis(b,0x24de0+i*8)) any|=uiHudGateAt_Metropolis(b,0x24de0+i*8)();
    if(any) return;
    (*(UiHudVoidFn *)(b+0x24da0))();
    uiUpdatePlayerHudBundles_Metropolis();
}

/* uiRenderHudAndCallbacks_Metropolis 105 instructions
 * proposed: uiRenderHudAndCallbacks == TSV_symbol 0x469380
 * contract: suppression guard; fade tick plus master/four primary/three secondary render callbacks; fallback render only for mode 0/5/0x11
 * confidence: high; risks: base may be null for callback phase but fallback rechecks it; callback returns are ORed without short-circuit
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRenderHudAndCallbacks_Metropolis(void)
{
    unsigned char *b; unsigned long long any=0; unsigned int saved; int i;
    if(g_uiHudCallbacksSuppressed_Metropolis) return;
    b=g_guiMemoryMapBase_Metropolis;
    if(b) {
        renderTickModeOverlayFadePulse_Metropolis();
        if(uiHudGateAt_Metropolis(b,0x24dbc)) any=(uiHudGateAt_Metropolis(b,0x24dbc)()!=0);
        for(i=0;i<4;i++) if(uiHudGateAt_Metropolis(b,0x24dc4+i*8)) any|=uiHudGateAt_Metropolis(b,0x24dc4+i*8)();
        for(i=0;i<3;i++) if(uiHudGateAt_Metropolis(b,0x24de4+i*8)) any|=uiHudGateAt_Metropolis(b,0x24de4+i*8)();
        if(any) return;
    }
    if((g_currentModeClass_Metropolis==0 || g_currentModeClass_Metropolis==5 || g_currentModeClass_Metropolis==0x11) && (b=g_guiMemoryMapBase_Metropolis)!=0) {
        (*(UiHudVoidFn *)(b+0x24d9c))();
        saved=g_projectionScalar_Metropolis; g_projectionScalar_Metropolis=0x3f1eb852;
        renderRefreshProjectionScalars_Metropolis(); uiRenderPlayerHudBundle_Metropolis();
        g_projectionScalar_Metropolis=saved; renderRefreshProjectionScalars_Metropolis();
    }
}

/* uiInitHudMemoryMap_Metropolis 58 instructions
 * proposed: uiInitHudMemoryMap == TSV_symbol 0x469688
 * contract: poison 0x40000-byte arena with 0xcd, clear twelve reset words, apply wide layout, placement-init memory map, and install level-dependent fallback callbacks
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks: arena/allocation/init results unchecked; global base is published only after callback choice but callback fields are written immediately after
 * evidence: level 0x1f5 selects raw callbacks 0x469528/0x469658; all other levels select mission-render and bundle-update adapters
 */
void uiInitHudMemoryMap_Metropolis(void)
{
    void *map; int i;
    for(i=0;i<0x40000;i++) g_uiHudMemoryArena_Metropolis[i]=0xcd;
    for(i=0;i<12;i++) g_uiHudResetWords_Metropolis[i]=0;
    uiApplyWideLayoutScaleMode_Metropolis();
    map=cppPlacementNewReturnBlock_Metropolis(0x24ee0,g_uiHudMemoryArena_Metropolis);
    map=guiMemoryMapInit_Metropolis(map,0x40000);
    g_guiMemoryMapBase_Metropolis=(unsigned char *)map;
    if(g_currentLevelId_Metropolis==0x1f5) {
        *(void **)((unsigned char *)map+0x24d9c)=g_uiLevel501RenderCallback_Metropolis;
        *(void **)((unsigned char *)map+0x24da0)=g_uiLevel501UpdateCallback_Metropolis;
    } else {
        *(void **)((unsigned char *)map+0x24d9c)=uiRenderMissionDefOverlay_Metropolis;
        *(void **)((unsigned char *)map+0x24da0)=uiUpdateHudMemoryMapBundles_Metropolis;
    }
}
