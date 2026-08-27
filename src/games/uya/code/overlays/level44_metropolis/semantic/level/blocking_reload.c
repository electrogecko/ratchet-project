/* Blocking scene reload and bootstrap wrapper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_levelBootstrapStage_Metropolis;                           /* 0x240408 */
extern int g_gfxFrameConfiguration_Metropolis;                         /* 0x24145c */
extern int g_levelRequestedConfiguration_Metropolis;                   /* 0x2481c0 */
extern int g_levelBackendTransientWord_Metropolis;                     /* 0x2481ec */
extern unsigned char g_levelBackendBusyByte_Metropolis;                /* 0x2257e7 */
extern int g_levelBackendHandles_Metropolis[6];                        /* 0x1fe230 */
extern int g_menuMainTransitionState_Metropolis;                       /* 0x1a46bc */
extern int g_menuSecondaryTransitionState_Metropolis;                  /* 0x1a46c4 */
extern int g_levelReloadState0_Metropolis;                             /* 0x259bd0 */
extern int g_levelReloadState1_Metropolis;                             /* 0x259bd4 */
extern int g_levelReloadState2_Metropolis;                             /* 0x259bd8 */
extern unsigned char g_levelReloadByte_Metropolis;                     /* 0x259ba8 */
extern int g_levelReloadFloat0_Metropolis;                             /* 0x259bac */
extern int g_levelReloadFloat1_Metropolis;                             /* 0x259bb8 */
extern int g_levelReloadFloat2_Metropolis;                             /* 0x259bbc */
extern unsigned char g_levelReloadDisplayByte0_Metropolis;             /* 0x2480e4 */
extern unsigned char g_levelReloadDisplayByte1_Metropolis;             /* 0x2480e5 */
extern unsigned char g_levelReloadDisplayByte2_Metropolis;             /* 0x2480e6 */
extern int g_levelReloadDisplayWord_Metropolis;                        /* 0x2480e8 */
extern int g_levelReloadDisplayFloat0_Metropolis;                      /* 0x2480ec */
extern int g_levelReloadDisplayFloat1_Metropolis;                      /* 0x2480f0 */
extern int g_levelReloadDisplayFloat2_Metropolis;                      /* 0x2480f4 */
extern unsigned char g_levelReloadDescriptor_Metropolis[];             /* 0x2657c0 */

extern int levelRunSceneTransition_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern void func_0x001264e0(int value);
extern void func_0x00194cb8(int mode, int arg1, int arg2, int arg3);
extern void func_0x00194760(void);
extern int func_0x00193680(void);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_0x00193c70(void);
extern void func_0x00193c40(void);
extern void renderSetScreenClearRgb_Metropolis(int red, int green, int blue);
extern void func_0x00195048(int configuration, void *descriptor);
extern void func_0x00139e08(int value);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern void func_0x00195ae8(void);
extern int levelLoadAdvanceStagedBootstrap_Metropolis(void);
extern void func_0x00194c78(int value);
extern int func_0x00194b28(int value);
extern void gfxRemoveDmaInterruptHandlers_Metropolis(void);

static void levelBlockingReloadPumpFrame(void)
{
    func_0x001264e0(0);
    func_0x00139e08(0);
    uiMenuUpdateTransitionState_Metropolis();
    modeOverlayDispatchCurrentState_Metropolis();
    func_0x00195ae8();
}

/* levelRunBlockingReload  166 instructions
 * contract : () -> void; unless the scene-transition fast path succeeds, shuts down backend handles, resets reload state, bootstraps synchronously, waits for menu/backend quiescence, and removes DMA handlers
 * confidence: high -- fast-path polarity, fade exception, six-handle loop, exact reset constants, two pump loops, backend drain, duplicated call, and final flag/handler order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bootstrap, menu, and backend waits are unbounded; handle shutdown treats every nonzero value including -1 as live
 */
void levelRunBlockingReload_Metropolis(void)
{
    int i;
    if (levelRunSceneTransition_Metropolis())
        return;

    if (g_levelRequestedConfiguration_Metropolis != 0x27)
        renderStepBlackFadeFrames_Metropolis(6);
    g_levelBootstrapStage_Metropolis = 0;
    g_gfxFrameConfiguration_Metropolis =
        g_levelRequestedConfiguration_Metropolis;
    func_0x001264e0(0);
    func_0x00194cb8(2, 0, 0, 0);
    func_0x00194760();
    (void)func_0x00193680();
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();
    g_levelBackendBusyByte_Metropolis = 1;
    for (i = 0; i < 6; ++i) {
        if (g_levelBackendHandles_Metropolis[i] != 0) {
            func_0x00193c70();
            func_0x00193c40();
            g_levelBackendTransientWord_Metropolis = 0;
            g_levelBackendHandles_Metropolis[i] = 0;
        }
    }

    g_levelReloadState2_Metropolis = 0x10;
    g_levelReloadState0_Metropolis = 0;
    g_levelReloadState1_Metropolis = 0;
    g_levelReloadByte_Metropolis = 0;
    g_levelReloadDisplayByte0_Metropolis = 0;
    g_levelReloadDisplayByte1_Metropolis = 0;
    g_levelReloadDisplayByte2_Metropolis = 0x10;
    g_levelReloadDisplayWord_Metropolis = 0;
    g_levelReloadDisplayFloat0_Metropolis = 0x49000000;
    g_levelReloadDisplayFloat1_Metropolis = 0x437F0000;
    g_levelReloadDisplayFloat2_Metropolis = 0x43000000;
    g_levelReloadFloat0_Metropolis = 0x49000000;
    g_levelReloadFloat1_Metropolis = 0x437F0000;
    g_levelReloadFloat2_Metropolis = 0x43000000;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    func_0x00195048(
        g_gfxFrameConfiguration_Metropolis,
        g_levelReloadDescriptor_Metropolis);
    g_levelBackendBusyByte_Metropolis = 1;

    do {
        levelBlockingReloadPumpFrame();
    } while (!levelLoadAdvanceStagedBootstrap_Metropolis());
    while (g_menuMainTransitionState_Metropolis != 2 ||
           g_menuSecondaryTransitionState_Metropolis >= 0)
        levelBlockingReloadPumpFrame();
    while (func_0x00193680() != 0) { }
    func_0x00193c40();
    func_0x00194c78(0);
    (void)func_0x00194b28(0);
    (void)func_0x00194b28(0);
    g_levelBackendBusyByte_Metropolis = 0;
    gfxRemoveDmaInterruptHandlers_Metropolis();
}
