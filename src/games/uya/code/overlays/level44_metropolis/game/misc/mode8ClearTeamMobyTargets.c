/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: mode8ClearTeamMobyTargets */

/* Mode-eight initialization, tracking, update, render, and teardown (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_mode8HoloshieldPlayerSlots_Metropolis[8][4];
extern unsigned char *g_mode8Players_Metropolis[8];
extern unsigned char *g_mode8TrackedMobies_Metropolis[16];              /* 0x249208 */
extern unsigned char *g_mode8EffectMoby_Metropolis;                     /* 0x2491f8 */
extern int g_mode8State0_Metropolis;                                    /* 0x249200 */
extern int g_mode8State1_Metropolis;                                    /* 0x249204 */
extern unsigned char g_mode8CameraEnabled_Metropolis;                   /* 0x2491cd */
extern unsigned short g_mode8RenderVariant_Metropolis;                  /* 0x2491ce */
extern unsigned int g_renderClearColor_Metropolis;                      /* 0x248044 */
extern unsigned char *g_particlePool_Metropolis;                        /* 0x248808 */
extern int g_particlePoolLastIndex_Metropolis;                          /* 0x248810 */
extern unsigned char *g_mobyDynamicBegin_Metropolis;
extern unsigned char *g_mobyDynamicEnd_Metropolis;
extern Moby *g_mobyActiveUpdateChainHead_Metropolis;
extern Moby g_mobyActiveUpdateChainSentinel_Metropolis;
extern unsigned int g_modeCurrentGameplayMode_Metropolis;               /* 0x2412a8 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern void *effectOClass03efCreate_Metropolis(float *scale, int arg);
extern void mode8RefreshTrackedMobies_Metropolis(void);
extern void vaDeletePart_Metropolis(void *part);
extern void renderQueueBlendStatePreset_Metropolis(int preset);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern void renderFrameViewPass_Metropolis(int view);
extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern int modeNoPendingBlockingOverlay_Metropolis(void);
extern void renderSetScreenClearRgb_Metropolis(int r, int g, int b);
extern void frameClearTransientRenderState_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void *mobyBuildActiveUpdateChainVu_Metropolis(void *sentinel);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);
extern void mobyAnimTickMain_Metropolis(Moby *moby);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern void mode8PartUpdateHookNoop_Metropolis(void);
extern void vaPartType58UpdateAlphaScaleFall_Metropolis(void *part);
extern void frameUpdateGameplayCounters_Metropolis(void);

/* mode8ClearTeamMobyTargets  20 instructions
 * contract : () -> void; clears target field +0x98 on all nonnull entries in the eight-by-four team table
 * confidence: high -- dimensions, traversal order, null gate, and field are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */

/* mode8ClearTeamMobyTargets  20 instructions
 * contract : () -> void; clears target field +0x98 on all nonnull entries in the eight-by-four team table
 * confidence: high -- dimensions, traversal order, null gate, and field are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8ClearTeamMobyTargets_Metropolis(void)
{
    int team, slot;
    for (team = 0; team < 8; ++team)
        for (slot = 0; slot < 4; ++slot)
            if (g_mode8HoloshieldPlayerSlots_Metropolis[team][slot] != 0)
                *(int *)(g_mode8HoloshieldPlayerSlots_Metropolis[team][slot] + 0x98) = 0;
}