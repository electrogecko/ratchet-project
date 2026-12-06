/* Level loading-scene render, unload, finalization, and transition loop
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int g_levelHeaderFlags_Metropolis;
extern int g_loadingImagePrimaryReady_Metropolis;                      /* 0x245d30 */
extern int g_loadingImageSecondaryReady_Metropolis;                    /* 0x245d4c */
extern int g_renderDeferredCallbackCount_Metropolis;                   /* 0x248088 */
extern int g_renderRegisteredDrawRoutineCount_Metropolis;              /* 0x24808c */
extern int g_renderLoadingPassSentinel_Metropolis;                     /* 0x2481d8 */
extern unsigned int g_gsLoadingTextureBase_Metropolis;                 /* 0x1fc5d8 */
extern unsigned int g_runtimeSceneFlags_Metropolis;                    /* 0x25ba10 */
extern unsigned char g_assetTransferSuppressed_Metropolis;            /* 0x2257e7 */
extern int g_levelAudioResourceSlots_Metropolis[6];                    /* 0x1fe230 */
extern int g_audioTransientState_Metropolis;                           /* 0x2481ec */
extern int g_sceneTransitionMenuMainState_Metropolis;                  /* 0x1a46bc */
extern int g_sceneTransitionMenuSecondaryState_Metropolis;             /* 0x1a46c4 */
extern int g_levelReloadExternalLatch_Metropolis;                      /* 0x1a46dc */
extern short g_levelReloadSelection_Metropolis;                        /* 0x1a4578 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;               /* 0x24057c */
extern int g_levelBlockingReloadIndex_Metropolis;                      /* 0x2481c0 */
extern int g_gfxFrameConfiguration_Metropolis;                         /* 0x24145c */
extern int g_levelSceneLoadGate_Metropolis;                            /* 0x24040c */
extern int g_levelSceneLoadProgress_Metropolis;                        /* 0x240408 */
extern unsigned char g_levelSceneReady_Metropolis;                     /* 0x2459b0 */
extern unsigned char g_levelBootstrapComplete_Metropolis;              /* 0x2459b1 */
extern unsigned char g_levelUseLoadingClearPackets_Metropolis;         /* 0x2459d4 */
extern int g_levelSelectedTransitionCase_Metropolis;                   /* 0x244000 */
extern float g_levelLoadingFadeScalar_Metropolis;                      /* 0x2459d0 */
extern int g_levelAudioBackendPending_Metropolis;                      /* 0x2492c0 */
extern void (*g_levelSceneFinalizeCallback_Metropolis)(void);          /* 0x2459a4 */
extern void *g_vaOcclusionAddress_Metropolis;
extern unsigned int g_vaGsFrame_Metropolis;
extern unsigned int g_currentCollisionCellPayload_Metropolis[];

extern void renderRefreshProjectionScalars_Metropolis(void);
extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void levelRenderLoadingDynamicModels_Metropolis(void);
extern void vaSetupGifPaging_Metropolis(int mode);
extern void runDeferredCallbacks_Metropolis(void);
extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern void func_0x001264e0(int value);
extern void vaFlushPartDma_Metropolis(void);
extern void gfxKickVu1Microprogram_Metropolis(unsigned int address);
extern void vaDoGifPaging_Metropolis(void);
extern void renderRunRegisteredDrawRoutines_Metropolis(void);
extern void renderFinishViewportPass_Metropolis(int viewport);
extern void loadingImageEmitPrimaryMainPacket_Metropolis(int index);
extern void loadingImageEmitPrimaryOverlayPacket_Metropolis(void);
extern void loadingImageEmitSecondaryPackets_Metropolis(int index);
extern void memFill32_Metropolis(void *dst, int value, int count);
extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern void vaModeApplyPendingChange_Metropolis(void);
extern void func_0x00194cb8(int a, int b, int c, int d, int e);
extern void func_0x00194760(void);
extern int func_0x00193680(void);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_0x00193c70(void);
extern void func_0x00193c40(void);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern void func_0x00194c78(int value);
extern void assetPumpTransfersUntilIdle_Metropolis(int waitForGlobalTransfer);
extern void func_0x00195ae8(void);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern int levelLoadKickTransitionPackageTransfer_Metropolis(void);
extern void func_0x00194b28(int value);
extern void gfxRemoveDmaInterruptHandlers_Metropolis(void);
extern int levelLoadAdvanceStagedBootstrap_Metropolis(void);
extern void func_0x00139e08(int value);
extern void renderResetPerFrameToggles_Metropolis(void);
extern int levelPrepareSceneTransition_Metropolis(void);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void renderQueueOverlayDrawEnvPacket_Metropolis(void);
extern void renderQueueClearAndDefaultGifState_Metropolis(int mode);
extern void levelEmitLoadingClearGifState_Metropolis(void);
extern void renderQueueMainDrawEnvPacket_Metropolis(void);
extern void renderQueueBlendStatePreset_Metropolis(int preset);
extern void padUpdateAllControllers_Metropolis(void);
extern int levelTickSceneLoadCallbacks_Metropolis(int postLoadReady);
extern void collisionCellRefreshForOcclusion_Metropolis(void);
extern void levelRenderLoadingFrameTail_Metropolis(void);
extern void gfxWaitFrameDmaMask_Metropolis(unsigned int mask);

/* levelRenderLoadingSceneFrame  101 instructions
 * contract : () -> void; renders dynamic models, particle/VU and registered loading passes, finalizes viewport zero, and emits pending loading-image packets
 * confidence: high -- flags, paging boundaries, deferred/draw gates, GS values, flush/microprogram order, signed texture-base shifts, image calls, and secondary clear are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelRenderLoadingSceneFrame_Metropolis(void)
{
    g_loadingImagePrimaryReady_Metropolis = 0;
    renderRefreshProjectionScalars_Metropolis();
    renderRefreshCameraBasisVectors_Metropolis();
    if ((g_levelHeaderFlags_Metropolis & 1) != 0)
        levelRenderLoadingDynamicModels_Metropolis();

    vaSetupGifPaging_Metropolis(1);
    if (g_renderDeferredCallbackCount_Metropolis != 0)
        runDeferredCallbacks_Metropolis();
    gfxEmitExtendedGifStatePacket_Metropolis();
    vaVU0_addGSRegister_Metropolis(8, 5);
    vaVU0_addGSRegister_Metropolis(0x47, 0x53001);
    func_0x001264e0(0);
    vaFlushPartDma_Metropolis();
    g_renderLoadingPassSentinel_Metropolis = 9;
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
    gfxKickVu1Microprogram_Metropolis(0x100AE0);
    func_0x001264e0(0);
    vaDoGifPaging_Metropolis();

    if (g_renderRegisteredDrawRoutineCount_Metropolis != 0) {
        unsigned long long shifted =
            (unsigned long long)(long long)
                ((int)g_gsLoadingTextureBase_Metropolis >> 13);
        vaSetupGifPaging_Metropolis(1);
        vaVU0_addGSRegister_Metropolis(0x4E, shifted | 0x131000000ULL);
        gfxEmitExtendedGifStatePacket_Metropolis();
        renderRunRegisteredDrawRoutines_Metropolis();
        vaVU0_addGSRegister_Metropolis(0x4E, shifted | 0x31000000ULL);
        vaDoGifPaging_Metropolis();
    }

    renderFinishViewportPass_Metropolis(0);
    if (g_loadingImagePrimaryReady_Metropolis != 0) {
        loadingImageEmitPrimaryMainPacket_Metropolis(0);
        loadingImageEmitPrimaryOverlayPacket_Metropolis();
    }
    if (g_loadingImageSecondaryReady_Metropolis != 0) {
        loadingImageEmitSecondaryPackets_Metropolis(0);
        g_loadingImageSecondaryReady_Metropolis = 0;
    }
}

/* levelUnloadCurrentSceneFallback  123 instructions
 * contract : () -> void; forces mode six, tears down scene/audio resources, drains UI and backend work, fades black, restores the requested scene config, transfers its package, and removes DMA handlers
 * confidence: high -- five-lane mode/backend calls, six-slot loop, two distinct wait loops, conditional latch/halfword clears, prompt mask, transfer-byte transitions, config copy, package kick, and teardown order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both transition-state and backend wait loops are unbounded
 */
void levelUnloadCurrentSceneFallback_Metropolis(void)
{
    int i;
    memFill32_Metropolis(g_currentCollisionCellPayload_Metropolis, -1, 0x80);
    vaModeRequestChange_Metropolis(6, 2, 0, 0, 0);
    vaModeApplyPendingChange_Metropolis();
    g_runtimeSceneFlags_Metropolis |= 0x80000000u;
    func_0x001264e0(0);
    func_0x00194cb8(2, 0, 0, 0, 0);
    func_0x00194760();
    (void)func_0x00193680();
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();
    g_assetTransferSuppressed_Metropolis = 1;

    for (i = 0; i < 6; ++i) {
        if (g_levelAudioResourceSlots_Metropolis[i] != 0) {
            func_0x00193c70();
            func_0x00193c40();
            g_audioTransientState_Metropolis = 0;
            g_levelAudioResourceSlots_Metropolis[i] = 0;
        }
    }
    while (g_sceneTransitionMenuMainState_Metropolis >= 3 ||
           g_sceneTransitionMenuSecondaryState_Metropolis >= 0) {
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
    }
    if (g_levelReloadExternalLatch_Metropolis != 0)
        g_levelReloadExternalLatch_Metropolis = 0;
    if (g_levelReloadSelection_Metropolis >= 0)
        g_levelReloadSelection_Metropolis = -1;
    g_modeOverlayPromptFlags_Metropolis &= ~0x200u;
    func_0x00194c78(0);
    g_assetTransferSuppressed_Metropolis = 0;
    assetPumpTransfersUntilIdle_Metropolis(1);
    while (func_0x00193680() != 0)
        func_0x00195ae8();
    g_assetTransferSuppressed_Metropolis = 1;
    renderStepBlackFadeFrames_Metropolis(6);
    g_gfxFrameConfiguration_Metropolis = g_levelBlockingReloadIndex_Metropolis;
    (void)levelLoadKickTransitionPackageTransfer_Metropolis();
    func_0x00194b28(0);
    g_assetTransferSuppressed_Metropolis = 0;
    gfxRemoveDmaInterruptHandlers_Metropolis();
}

/* levelFinalizeSceneTransition  79 instructions
 * contract : () -> void; completes staged bootstrap, drives the menu to its exact terminal pair, drains audio/backend work, removes handlers, invokes the optional final callback, and resets frame toggles
 * confidence: high -- bootstrap normalization/store, both loop predicates and call orders, conditional audio call, duplicated reset call, transfer byte, callback gate, and final reset are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bootstrap, menu-state, and backend waits are all unbounded
 */
void levelFinalizeSceneTransition_Metropolis(void)
{
    g_levelSceneLoadGate_Metropolis = 0;
    if (g_levelBootstrapComplete_Metropolis == 0) {
        do {
            func_0x001264e0(0);
            func_0x00139e08(0);
            func_0x00195ae8();
            uiMenuUpdateTransitionState_Metropolis();
            modeOverlayDispatchCurrentState_Metropolis();
            g_levelBootstrapComplete_Metropolis =
                levelLoadAdvanceStagedBootstrap_Metropolis() != 0;
        } while (g_levelBootstrapComplete_Metropolis == 0);
    }
    while (g_sceneTransitionMenuMainState_Metropolis != 2 ||
           g_sceneTransitionMenuSecondaryState_Metropolis >= 0) {
        func_0x001264e0(0);
        func_0x00139e08(0);
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        func_0x00195ae8();
    }
    if (g_levelAudioBackendPending_Metropolis != 0)
        func_0x00193c70();
    while (func_0x00193680() != 0)
        func_0x00195ae8();
    func_0x00193c40();
    func_0x00194c78(0);
    func_0x00194b28(0);
    func_0x00194b28(0);
    g_assetTransferSuppressed_Metropolis = 0;
    gfxRemoveDmaInterruptHandlers_Metropolis();
    if (g_levelSceneFinalizeCallback_Metropolis != 0)
        g_levelSceneFinalizeCallback_Metropolis();
    renderResetPerFrameToggles_Metropolis();
}

/* levelRunSceneTransition  100 instructions
 * contract : () -> true; chooses fallback unload or runs the loading frame loop through one final packet-queue iteration, optional residual fade, and finalization
 * confidence: high -- service calls, signed reload gate, readiness/bootstrap bytes, complete per-frame order, clear-packet branch, callback-result timing, occlusion refresh, frame increment, progress test, final wait/fade, and literal return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * The callback result is checked only at the top of the next iteration. Thus a
 * nonzero result still permits one final flush/swap and draw-environment packet
 * sequence before the loop exits.
 */
int levelRunSceneTransition_Metropolis(void)
{
    int callbackResult = 0;
    func_0x00195ae8();
    if (g_levelBlockingReloadIndex_Metropolis < 0) {
        levelUnloadCurrentSceneFallback_Metropolis();
        return 1;
    }

    func_0x00195ae8();
    (void)levelPrepareSceneTransition_Metropolis();
    func_0x00195ae8();
    g_levelSceneReady_Metropolis = 0;
    g_levelBootstrapComplete_Metropolis = 0;

    for (;;) {
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
        renderQueueOverlayDrawEnvPacket_Metropolis();
        if (g_levelUseLoadingClearPackets_Metropolis == 0)
            renderQueueClearAndDefaultGifState_Metropolis(1);
        else
            levelEmitLoadingClearGifState_Metropolis();
        renderQueueMainDrawEnvPacket_Metropolis();
        renderQueueBlendStatePreset_Metropolis(0);
        if (callbackResult != 0)
            break;

        renderResetPerFrameToggles_Metropolis();
        padUpdateAllControllers_Metropolis();
        func_0x00195ae8();
        callbackResult = levelTickSceneLoadCallbacks_Metropolis(
            g_levelSceneReady_Metropolis);
        g_vaOcclusionAddress_Metropolis = 0;
        collisionCellRefreshForOcclusion_Metropolis();
        levelRenderLoadingFrameTail_Metropolis();
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        gfxWaitFrameDmaMask_Metropolis(1);
        func_0x00139e08(0);
        ++g_vaGsFrame_Metropolis;
        if (g_levelSelectedTransitionCase_Metropolis == 0)
            g_levelBootstrapComplete_Metropolis =
                levelLoadAdvanceStagedBootstrap_Metropolis() != 0;
        g_levelSceneReady_Metropolis = g_levelSceneLoadProgress_Metropolis >= 2;
    }

    gfxWaitFrameDmaMask_Metropolis(1);
    func_0x00139e08(0);
    if (g_levelLoadingFadeScalar_Metropolis > 0.0f)
        renderStepBlackFadeFrames_Metropolis(2);
    levelFinalizeSceneTransition_Metropolis();
    return 1;
}
