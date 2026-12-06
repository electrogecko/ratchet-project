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
int levelGetPreviousSceneId_Metropolis(void)
{
    return g_levelPreviousSceneId_Metropolis;
}

/* levelGetLoadedSceneId  2 instructions
 * contract : () -> sceneId; returns the currently loaded scene id
 * confidence: exact -- delay-slot load
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelGetLoadedSceneId_Metropolis(void)
{
    return g_levelLoadedSceneId_Metropolis;
}

/* levelSceneLoadHasAdvanced  10 instructions
 * contract : () -> bool; true only when the scene-load gate is set and progress is at least two
 * confidence: exact -- absolute gate, progress comparison, and normalized result are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelSceneLoadHasAdvanced_Metropolis(void)
{
    return g_levelSceneLoadGate_Metropolis != 0 &&
           g_levelSceneLoadProgress_Metropolis >= 2;
}

/* levelSetLoadingFadeScalar  2 instructions
 * contract : (fade) -> void; stores the raw loading fade scalar without clamping
 * confidence: exact -- f12 delay-slot store
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelSetLoadingFadeScalar_Metropolis(float fade)
{
    g_levelLoadingFadeScalar_Metropolis = fade;
}

/* levelUpdateLoadingFadeScalar  41 instructions
 * contract : (frame,duration,fadeIn,fadeOut) -> void; builds a trapezoidal visibility curve and stores its inverse as black-overlay strength
 * confidence: high -- boundary inequalities, integer-to-float conversions, both divisors, unit plateau, and final inversion are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fade-in/out divisors are trusted and can be zero for caller combinations that reach their branches
 */
void levelUpdateLoadingFadeScalar_Metropolis(
    int frame, int duration, int fadeInFrames, int fadeOutFrames)
{
    int lastFrame = duration - 1;
    float visible;

    if (frame <= 0 || frame >= lastFrame) {
        visible = 0.0f;
    } else if (frame <= fadeInFrames) {
        visible = (float)frame / (float)fadeInFrames;
    } else if (frame > lastFrame - fadeOutFrames) {
        visible = (float)(lastFrame - frame) / (float)fadeOutFrames;
    } else {
        visible = 1.0f;
    }
    g_levelLoadingFadeScalar_Metropolis = 1.0f - visible;
}

/* levelUpdateFixedLoadingFade  19 instructions
 * contract : () -> timerActive; decrements the fixed timer and updates a 300-frame fade with fifteen-frame ends
 * confidence: high -- timer address, normalized helper result, signed frame halfword, and four update arguments are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelUpdateFixedLoadingFade_Metropolis(void)
{
    int active = vaFastDecTimeInt_Metropolis(
        &g_levelLoadingFixedTimer_Metropolis) != 0;
    levelUpdateLoadingFadeScalar_Metropolis(
        g_levelSceneLoadFrame_Metropolis, 300, 15, 15);
    return active;
}

/* levelDrawLoadingFadeOverlay  20 instructions
 * contract : () -> void; sets the loading overlay GS state and draws black with trunc(fade*128) alpha
 * confidence: high -- GS register/value, scalar, multiplier, plain truncation, and RGBA lanes are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Ghidra's FCSR-dependent ROUND/FLOOR pair is an export artefact. Retail uses
 * one `trunc.w.s` regardless of the runtime rounding mode.
 */
void levelDrawLoadingFadeOverlay_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
    vaDrawScreenOverlay_Metropolis(
        0, 0, 0, (int)(g_levelLoadingFadeScalar_Metropolis * 128.0f));
}

/* levelRenderLoadingFrameTail  19 instructions
 * contract : () -> void; refreshes loading render state, invokes the optional frame callback, draws fade, and queues the trailing state packet
 * confidence: high -- call/store order, -1 sentinel, null gate, callback ABI, and final two calls are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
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
