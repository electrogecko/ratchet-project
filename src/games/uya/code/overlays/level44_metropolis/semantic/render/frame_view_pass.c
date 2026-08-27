/* Per-view frame rendering orchestration (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FrameStateQword {
    unsigned long long lo;
    unsigned long long hi;
} FrameStateQword;

extern int g_renderFramePolicy_Metropolis;                                /* 0x248044 */
extern unsigned char *g_renderWorldContext_Metropolis;                    /* 0x248fa0 */
extern int g_renderActiveBucket_Metropolis;                               /* 0x2481d8 */
extern int g_renderLoadingPrimaryPending_Metropolis;                      /* 0x245d30 */
extern int g_renderLoadingPrimaryAux_Metropolis;                          /* 0x245d34 */
extern int g_renderLoadingSecondaryPending_Metropolis;                    /* 0x245d4c */
extern int g_renderLoadingSecondaryPrevious_Metropolis;                   /* 0x245d50 */
extern int renderPreWorldGifCallbackCount_Metropolis;
extern int renderPostWorldGifCallbackCount_Metropolis;
extern int renderDeferredCallbackCount_Metropolis;
extern int renderRegisteredDrawRoutineCount_Metropolis;
extern int renderScreenSpriteCallbackCount_Metropolis;
extern unsigned char SCREEN_INSERT_EFFECT;                               /* 0x2426a0 */
extern unsigned char SCREEN_VISIBOMB_EFFECT;                             /* 0x242624 */
extern void *g_renderVisibombEffectRecord_Metropolis;                    /* 0x242688 */
extern int g_renderGameMode_Metropolis;                                  /* 0x2412a8 */
extern int g_renderViewportMode_Metropolis;                              /* 0x242a94 */
extern int g_renderHudScratchWord_Metropolis;                            /* 0x248398 */
extern int g_renderSelectedUiGroup_Metropolis;                           /* 0x241298 */
extern unsigned char g_renderViewRecords_Metropolis[];                   /* 0x24a040 */
extern unsigned char g_renderViewOverlayR_Metropolis;                    /* 0x245040 */
extern unsigned char g_renderViewOverlayG_Metropolis;                    /* 0x245041 */
extern unsigned char g_renderViewOverlayB_Metropolis;                    /* 0x245042 */
extern unsigned char g_renderViewOverlayA_Metropolis;                    /* 0x245043 */
extern float g_renderBlackFade_Metropolis;                               /* 0x248050 */
extern float g_renderWhiteFadeByView_Metropolis[];                       /* 0x248058 */
extern unsigned int g_renderVu1TimingCounter_Metropolis;                 /* 0x10000800 */
extern int g_renderFovCalibrationMode_Metropolis;                        /* 0x1a5990 */
extern float g_renderVu1TimingRatio_Metropolis;                          /* 0x2481cc */
extern FrameStateQword g_renderProjectionStateB10_Metropolis;            /* 0x259b10 */
extern FrameStateQword g_renderProjectionStateB20_Metropolis;            /* 0x259b20 */
extern FrameStateQword g_renderProjectionStateB40_Metropolis;            /* 0x259b40 */
extern FrameStateQword g_renderTerrainUploadState_Metropolis[];          /* 0x3b8060 */
extern int collisionCellOverrideMode_Metropolis;                         /* 0x248210 */

extern void renderQueueBlendStatePreset_Metropolis(int preset);
extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void mobyAnimBlendRegistryTick_Metropolis(void);
extern void collisionCellRefreshForOcclusion_Metropolis(void);
extern void renderEmitBaseVu1GsState_Metropolis(void);
extern void renderDrawDynamicModelPass_Metropolis(void);
extern void gfxBeginTerrainRenderPass_Metropolis(void);
extern void gfxEmitFrameSectionMarker_Metropolis(unsigned int marker);
extern void gfxRenderTerrainPass_Metropolis(void);
extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void vaSetupGifPaging_Metropolis(int preserveState);
extern void renderRunPreWorldGifCallbacks_Metropolis(void);
extern void renderRunPostWorldGifCallbacks_Metropolis(void);
extern void vaDoGifPaging_Metropolis(void);
extern void gfxEmitDefaultGifStatePacket_Metropolis(void);
extern void gfxRenderWorldGeometryPass_Metropolis(void);
extern void renderDrawScreenInsertEffect_Metropolis(void *effectRecord);
extern void mobyRenderMode2PreviewPass_Metropolis(void);
extern void mobyRenderDrawAll_Metropolis(void);
extern void runDeferredCallbacks_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long long value);
extern void effectDrawLatchedWorldScreenBurst_Metropolis(void);
extern void renderEnsureDefaultEffectTexture_Metropolis(void);
extern void func_0x001264e0(int mode);
extern void vaFlushPartDma_Metropolis(void);
extern void renderRunRegisteredDrawRoutines_Metropolis(void);
extern void loadingImageEmitPrimaryMainPacket_Metropolis(void);
extern void loadingImageEmitPrimaryOverlayPacket_Metropolis(void);
extern void loadingImageEmitSecondaryPackets_Metropolis(void);
extern void renderRunScreenSpriteCallbacks_Metropolis(void);
extern void effectDrawQueuedScreenSpritesForBucket_Metropolis(unsigned char bucket);
extern void renderQueueLoadingFadeStatePacket_Metropolis(void);
extern int vaModeIsPendingChange_Metropolis(int mode);
extern void renderTickMenuFadePanel_Metropolis(void);
extern void guiSetWideScaleFlag_Metropolis(int enabled);
extern void uiRenderHudAndCallbacks_Metropolis(void);
extern void hudNotifyRenderSlotsAndFade_Metropolis(void);
extern void uiUpdateAndDrawMissionDefOverlayFade_Metropolis(void);
extern void uiEngineDrainPostRenderCallbacks_Metropolis(void);
extern void uiEngineRenderSelectedGroup_Metropolis(int group);
extern void uiEngineDrainPreRenderCallbacks_Metropolis(void);
extern void uiMsgRenderPopup_Metropolis(void);
extern void renderDrawTimedLevelMessage_Metropolis(void);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern void renderDrawVisibombScreenEffect_Metropolis(void);
extern void gfxKickVu1Microprogram_Metropolis(unsigned int address);
extern void gfxWaitFrameDmaMask_Metropolis(int mask);
extern void gfxDrawTerrainBucketIndexList_Metropolis(void *list);
extern void gfxPatchTerrainMaterialRegs_Metropolis(void);
extern void metropolisRecoveredDirectCall_004be460(void);
extern void metropolisRecoveredDirectCall_004ba5c0(void);
extern void gfxDrawWorldBucketIndexList_Metropolis(void *list);
extern void gfxPatchWorldMaterialTextureRegs_Metropolis(void);
extern void mobyRenderPatchClassMaterialRegs_Metropolis(void);
extern void renderFinishViewportPass_Metropolis(int viewSlot);

/* renderFrameViewPass  1836 bytes / 459 instructions
 * contract : (viewSlot) -> void; orchestrates one view's scene, effects, UI, overlays, DMA waits, and material patching
 * confidence: high -- every policy bit, callback gate/order, loading rechecks, UI scratch restore, fade asymmetry, DMA mask, and final reset are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : viewSlot is unchecked; white-fade gating intentionally reads slot zero while alpha reads the selected slot
 *
 * Policy bits 1/2/4/8/0x10 select dynamic models, terrain begin/draw, world, and mobies. Bit 0x20
 * enables custom GIF/effect phases; 0x80 enables HUD/UI inside the 0x180 menu gate; 0x40 enables
 * final overlays. Fixed section markers and DMA waits are emitted even when their associated draw is disabled.
 *
 * ## WHITE FADE GATES AND CLAMPS SLOT ZERO ONLY
 *
 * The white overlay runs only when `whiteFadeByView[0] > 0` and viewport mode is zero. Only slot zero
 * is clamped to one, but alpha is calculated from `whiteFadeByView[viewSlot]`. Other slots can thus
 * supply negative or greater-than-one alpha whenever slot zero opens the gate. Both fades explicitly
 * truncate after multiplying by 128.
 *
 * Primary loading output rechecks its pending flag after the main packet call before emitting the
 * overlay packet. Secondary loading captures the possibly modified flag after its call, clears it,
 * and transfers that captured value to the previous slot.
 */
void renderFrameViewPass_Metropolis(int viewSlot)
{
    int savedHudWord;
    int secondaryState;

    if (g_renderWorldContext_Metropolis == 0 ||
        *(short *)(g_renderWorldContext_Metropolis + 4) != 0 ||
        (g_renderFramePolicy_Metropolis & 1) == 0) {
        renderQueueBlendStatePreset_Metropolis(0);
    }
    renderRefreshCameraBasisVectors_Metropolis();
    mobyAnimBlendRegistryTick_Metropolis();
    collisionCellRefreshForOcclusion_Metropolis();
    renderEmitBaseVu1GsState_Metropolis();
    g_renderActiveBucket_Metropolis = -1;
    g_renderLoadingPrimaryPending_Metropolis = 0;
    g_renderLoadingPrimaryAux_Metropolis = 0;

    if (g_renderWorldContext_Metropolis != 0 && (g_renderFramePolicy_Metropolis & 1) != 0)
        renderDrawDynamicModelPass_Metropolis();
    if ((g_renderFramePolicy_Metropolis & 2) != 0)
        gfxBeginTerrainRenderPass_Metropolis();
    gfxEmitFrameSectionMarker_Metropolis(0x02010000);
    if ((g_renderFramePolicy_Metropolis & 4) != 0)
        gfxRenderTerrainPass_Metropolis();
    gfxEmitFrameSectionMarker_Metropolis(0x02020000);

    if ((g_renderFramePolicy_Metropolis & 0x20) != 0 &&
        renderPreWorldGifCallbackCount_Metropolis != 0) {
        gfxEmitExtendedGifStatePacket_Metropolis(); vaSetupGifPaging_Metropolis(1);
        renderRunPreWorldGifCallbacks_Metropolis(); vaDoGifPaging_Metropolis();
        gfxEmitDefaultGifStatePacket_Metropolis();
    }
    if ((g_renderFramePolicy_Metropolis & 8) != 0)
        gfxRenderWorldGeometryPass_Metropolis();
    gfxEmitFrameSectionMarker_Metropolis(0x02040000);
    if (SCREEN_INSERT_EFFECT != 0)
        renderDrawScreenInsertEffect_Metropolis(&SCREEN_INSERT_EFFECT);
    if ((g_renderFramePolicy_Metropolis & 0x20) != 0 &&
        renderPostWorldGifCallbackCount_Metropolis != 0) {
        gfxEmitExtendedGifStatePacket_Metropolis(); vaSetupGifPaging_Metropolis(1);
        renderRunPostWorldGifCallbacks_Metropolis(); vaDoGifPaging_Metropolis();
        gfxEmitDefaultGifStatePacket_Metropolis();
    }
    if ((g_renderFramePolicy_Metropolis & 0x10) != 0) {
        if (g_renderGameMode_Metropolis == 2) mobyRenderMode2PreviewPass_Metropolis();
        else mobyRenderDrawAll_Metropolis();
    }
    gfxEmitFrameSectionMarker_Metropolis(0x02080000);
    vaSetupGifPaging_Metropolis(0);

    if ((g_renderFramePolicy_Metropolis & 0x20) != 0) {
        gfxEmitExtendedGifStatePacket_Metropolis();
        if (renderDeferredCallbackCount_Metropolis != 0) runDeferredCallbacks_Metropolis();
        vaVU0_addGSRegister_Metropolis(0x42, 0x8000000048ULL);
        effectDrawLatchedWorldScreenBurst_Metropolis();
        gfxEmitExtendedGifStatePacket_Metropolis(); renderEnsureDefaultEffectTexture_Metropolis();
        vaVU0_addGSRegister_Metropolis(8, 5);
        gfxEmitExtendedGifStatePacket_Metropolis();
        vaVU0_addGSRegister_Metropolis(0x47, 0x53001);
        func_0x001264e0(0); vaFlushPartDma_Metropolis();
        g_renderActiveBucket_Metropolis = 9;
        vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
        if (renderRegisteredDrawRoutineCount_Metropolis != 0) {
            gfxEmitExtendedGifStatePacket_Metropolis();
            renderRunRegisteredDrawRoutines_Metropolis();
        }
        vaDoGifPaging_Metropolis();
        if (g_renderLoadingPrimaryPending_Metropolis != 0) {
            loadingImageEmitPrimaryMainPacket_Metropolis();
            if (g_renderLoadingPrimaryPending_Metropolis != 0)
                loadingImageEmitPrimaryOverlayPacket_Metropolis();
        }
        secondaryState = g_renderLoadingSecondaryPending_Metropolis;
        if (secondaryState != 0) {
            loadingImageEmitSecondaryPackets_Metropolis();
            secondaryState = g_renderLoadingSecondaryPending_Metropolis;
        }
        g_renderLoadingSecondaryPending_Metropolis = 0;
        g_renderLoadingSecondaryPrevious_Metropolis = secondaryState;
        vaSetupGifPaging_Metropolis(0);
        if (renderScreenSpriteCallbackCount_Metropolis != 0) {
            gfxEmitExtendedGifStatePacket_Metropolis();
            renderRunScreenSpriteCallbacks_Metropolis();
        }
        vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
        effectDrawQueuedScreenSpritesForBucket_Metropolis((unsigned char)viewSlot);
        vaDoGifPaging_Metropolis();
    }

    renderQueueLoadingFadeStatePacket_Metropolis();
    vaSetupGifPaging_Metropolis(0);
    gfxEmitExtendedGifStatePacket_Metropolis();
    if ((g_renderFramePolicy_Metropolis & 0x180) != 0 &&
        vaModeIsPendingChange_Metropolis(3) == 0) {
        vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
        renderTickMenuFadePanel_Metropolis();
        if ((g_renderFramePolicy_Metropolis & 0x80) != 0) {
            guiSetWideScaleFlag_Metropolis(0);
            uiRenderHudAndCallbacks_Metropolis();
            savedHudWord = g_renderHudScratchWord_Metropolis;
            hudNotifyRenderSlotsAndFade_Metropolis();
            g_renderHudScratchWord_Metropolis = savedHudWord;
            uiUpdateAndDrawMissionDefOverlayFade_Metropolis();
            uiEngineDrainPostRenderCallbacks_Metropolis();
            uiEngineRenderSelectedGroup_Metropolis(g_renderSelectedUiGroup_Metropolis);
            uiEngineDrainPreRenderCallbacks_Metropolis();
            uiMsgRenderPopup_Metropolis();
        }
    }
    if (g_renderGameMode_Metropolis == 2) renderDrawTimedLevelMessage_Metropolis();
    vaDoGifPaging_Metropolis();

    if ((g_renderFramePolicy_Metropolis & 0x40) != 0) {
        vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
        if (*(int *)(g_renderViewRecords_Metropolis + viewSlot * 0x460 + 0x450) != 0) {
            vaDrawScreenOverlay_Metropolis(g_renderViewOverlayR_Metropolis,
                                           g_renderViewOverlayG_Metropolis,
                                           g_renderViewOverlayB_Metropolis,
                                           g_renderViewOverlayA_Metropolis);
        }
        if (g_renderBlackFade_Metropolis > 0.0f && g_renderViewportMode_Metropolis == 0) {
            if (g_renderBlackFade_Metropolis > 1.0f) g_renderBlackFade_Metropolis = 1.0f;
            vaDrawScreenOverlay_Metropolis(0, 0, 0, (int)(g_renderBlackFade_Metropolis * 128.0f));
        }
        if (g_renderWhiteFadeByView_Metropolis[0] > 0.0f && g_renderViewportMode_Metropolis == 0) {
            if (g_renderWhiteFadeByView_Metropolis[0] > 1.0f)
                g_renderWhiteFadeByView_Metropolis[0] = 1.0f;
            vaDrawScreenOverlay_Metropolis(
                255, 255, 255, (int)(g_renderWhiteFadeByView_Metropolis[viewSlot] * 128.0f));
        }
        if (SCREEN_VISIBOMB_EFFECT != 0 && g_renderVisibombEffectRecord_Metropolis != 0)
            renderDrawVisibombScreenEffect_Metropolis();
    }

    gfxKickVu1Microprogram_Metropolis(0x100AE0);
    func_0x001264e0(0);
    g_renderVu1TimingRatio_Metropolis =
        (float)g_renderVu1TimingCounter_Metropolis /
        (g_renderFovCalibrationMode_Metropolis != 0 ? 11520.0f : 9600.0f);
    gfxWaitFrameDmaMask_Metropolis(2);
    if ((g_renderFramePolicy_Metropolis & 2) != 0) {
        gfxDrawTerrainBucketIndexList_Metropolis((void *)0x2B6800);
        gfxPatchTerrainMaterialRegs_Metropolis();
    }
    gfxWaitFrameDmaMask_Metropolis(4);
    if ((g_renderFramePolicy_Metropolis & 4) != 0) {
        g_renderTerrainUploadState_Metropolis[0] = g_renderProjectionStateB20_Metropolis;
        g_renderTerrainUploadState_Metropolis[1] = g_renderProjectionStateB10_Metropolis;
        g_renderTerrainUploadState_Metropolis[2] = g_renderProjectionStateB40_Metropolis;
        metropolisRecoveredDirectCall_004be460();
        metropolisRecoveredDirectCall_004ba5c0();
    }
    gfxWaitFrameDmaMask_Metropolis(8);
    if ((g_renderFramePolicy_Metropolis & 8) != 0) {
        gfxDrawWorldBucketIndexList_Metropolis((void *)0x2B4D60);
        gfxPatchWorldMaterialTextureRegs_Metropolis();
    }
    gfxWaitFrameDmaMask_Metropolis(0x10);
    if ((g_renderFramePolicy_Metropolis & 0x10) != 0)
        mobyRenderPatchClassMaterialRegs_Metropolis();
    renderFinishViewportPass_Metropolis(viewSlot);
    collisionCellOverrideMode_Metropolis = 0;
}
