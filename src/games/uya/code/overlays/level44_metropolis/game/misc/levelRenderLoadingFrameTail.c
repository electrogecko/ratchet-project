/* shelf-compile-profile: g8_opt_stack */

/* Level loading-scene identity, fade, and render-tail helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_levelPreviousSceneId_Metropolis;                           /* 0x2459cc */
extern int g_levelLoadedSceneId_Metropolis;                             /* 0x2459c8 */
extern float g_levelLoadingFadeScalar_Metropolis;                       /* 0x2459d0 */
extern int g_levelSceneLoadGate_Metropolis;                             /* 0x24040c */
extern int g_levelSceneLoadProgress_Metropolis;                         /* 0x240408 */
extern int g_levelLoadingFixedTimer_Metropolis;                         /* 0x2492f0 */
extern short g_levelSceneLoadFrame_Metropolis;                          /* 0x1fc4e2 */
extern int g_renderLoadingPassSentinel_Metropolis;                      /* 0x2481d8 */
extern void (*g_levelLoadingFrameCallback_Metropolis)(void);            /* 0x2459a0 */

extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void renderEmitBaseVu1GsState_Metropolis(void);
extern void renderQueueLoadingFadeStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern int vaFastDecTimeInt_Metropolis(int *timer);
void levelDrawLoadingFadeOverlay_Metropolis(void);
void levelUpdateLoadingFadeScalar_Metropolis(
    int frame, int duration, int fadeInFrames, int fadeOutFrames);

/* levelGetPreviousSceneId  2 instructions
 * contract : () -> sceneId; returns the previous scene id from the load-transition state
 * confidence: exact -- delay-slot load
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */

extern int levelGetPreviousSceneId_Metropolis(void);
extern int levelGetLoadedSceneId_Metropolis(void);
extern int levelSceneLoadHasAdvanced_Metropolis(void);
extern void levelSetLoadingFadeScalar_Metropolis(float fade);
extern void levelUpdateLoadingFadeScalar_Metropolis( int frame, int duration, int fadeInFrames, int fadeOutFrames);
extern int levelUpdateFixedLoadingFade_Metropolis(void);
extern void levelDrawLoadingFadeOverlay_Metropolis(void);

void levelRenderLoadingFrameTail_Metropolis(void)
{
    renderRefreshCameraBasisVectors_Metropolis();
    renderEmitBaseVu1GsState_Metropolis();
    g_renderLoadingPassSentinel_Metropolis = -1;
    if (g_levelLoadingFrameCallback_Metropolis != 0)
        g_levelLoadingFrameCallback_Metropolis();
    levelDrawLoadingFadeOverlay_Metropolis();
    renderQueueLoadingFadeStatePacket_Metropolis();
}
