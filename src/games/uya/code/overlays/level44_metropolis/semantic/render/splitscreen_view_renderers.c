/* Split-screen multiplayer view renderers and pass dispatch.
 * (Task 21 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern int DAT_00241298;
extern int DAT_00248614;
extern unsigned int DAT_00249064;
extern unsigned int DAT_00249068;
extern unsigned int DAT_00249074;
extern unsigned int DAT_0024909c;
extern unsigned int DAT_00249090;
extern unsigned int DAT_00249094;
extern unsigned int DAT_00249098;
extern unsigned int DAT_002490b8[];
extern unsigned int DAT_002490c8[];
extern unsigned int DAT_002490d8[];
extern unsigned int DAT_00249118[];
extern unsigned int DAT_002490e8[];
extern unsigned int DAT_002490f8[];
extern unsigned int DAT_00249108[];
extern unsigned int DAT_002490dc;
extern unsigned int DAT_002490a0;
extern void *DAT_002480c0[];
extern void *DAT_002480d0[];
extern unsigned int DAT_10000800;
extern int DAT_001a5990;
extern float DAT_002481cc;
extern float DAT_00247e90[];
extern int DAT_00242b80;
extern int DAT_002412a8;
extern int DAT_00242a94;
extern unsigned long long DAT_00240380;
extern int DAT_0024129c;
extern int DAT_00248044;
extern int DAT_00240484;
extern int *DAT_002412a0;

extern void vaRefreshViewPlayerMobyFlags_Metropolis(void);
extern void renderApplyViewportLayout_Metropolis(int viewportIndex);
extern void renderFrameViewPass_Metropolis(int viewSlot);
extern void gfxWaitFrameDmaMask_Metropolis(int mask);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void splitScreenSelectViewSlot1_Metropolis(void);
extern void splitScreenSelectViewSlot2_Metropolis(void);
extern void splitScreenSelectViewSlot3_Metropolis(void);
extern void func_0x00193680(void);
extern void renderFlushClipVolumeQueue_Metropolis(void);
extern void splitScreenRankViewSlotsByFrameAge_Metropolis(int count, int *rankedOut);
extern void fontInvalidateGsTextureCache_Metropolis(void);
extern void effectClearQueuedScreenSprites_Metropolis(void);
extern void renderEmitBaseVu1GsState_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int reg, int val);
extern void renderDrawSolidRect_Metropolis(int x0, int x1, int y0, int y1);
extern void vaSetupGifPaging_Metropolis(int pageCount);
extern int  vaModeIsPendingChange_Metropolis(int mode);
extern void uiEngineRenderSelectedGroup_Metropolis(int group);
extern void vaDoGifPaging_Metropolis(void);
extern void vaModeTickPostChangeCooldown_Metropolis(void);
extern void splitScreenRenderGameplayPass_Metropolis(void);
extern void func_0x00139e08(int arg);

/* splitScreenRenderViewSlot_Metropolis  0x00438388  768 bytes / 192 instructions
 * contract : (int viewSlot, int viewportIndex, int isFirstView, int skipSharedPrep) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by splitScreenRenderMultiplayerViews_Metropolis across 9 distinct call sites
 *
 * ## SPLIT-SCREEN VIEWPORT RENDER PASS
 *
 * Configures per-slot DMA render buffers, invokes pre-render view callback, applies viewport
 * dimensions, executes renderFrameViewPass_Metropolis, computes and records frame duration delta,
 * and flushes/swaps DMA double-buffers unless skipSharedPrep is active.
 */
void splitScreenRenderViewSlot_Metropolis(
    int viewSlot, int viewportIndex, int isFirstView, int skipSharedPrep)
{
    unsigned long long cycleCount;
    float divisor;
    int currentSlot;
    void (**preCallbacks)(void);
    void (**postCallbacks)(void);

    DAT_00241298 = viewSlot;
    vaRefreshViewPlayerMobyFlags_Metropolis();

    preCallbacks = (void (**)(void))DAT_002480c0;
    if (preCallbacks[viewSlot] != (void *)0) {
        preCallbacks[viewSlot]();
    }

    renderApplyViewportLayout_Metropolis(viewportIndex);
    if (isFirstView == 0) {
        DAT_00248614 = 1;
    }

    DAT_00249064 = DAT_002490b8[DAT_00241298];
    DAT_00249068 = DAT_002490c8[DAT_00241298];
    DAT_00249074 = DAT_002490d8[DAT_00241298];
    DAT_0024909c = DAT_00249118[DAT_00241298];
    DAT_00249090 = DAT_002490e8[DAT_00241298];
    DAT_00249094 = DAT_002490f8[DAT_00241298];
    DAT_00249098 = DAT_00249108[DAT_00241298];

    cycleCount = (unsigned long long)DAT_10000800;
    divisor = (DAT_001a5990 != 0) ? 11520.0f : 9600.0f;

    renderFrameViewPass_Metropolis(viewSlot);

    currentSlot = DAT_00241298;
    DAT_00247e90[viewSlot] = DAT_002481cc - (float)cycleCount / divisor;
    DAT_002490e8[currentSlot] = DAT_00249090;
    DAT_002490f8[currentSlot] = DAT_00249094;
    DAT_00249108[currentSlot] = DAT_00249098;

    if (currentSlot != 0) {
        DAT_00249064 = DAT_002490b8[0];
        DAT_00249068 = DAT_002490c8[0];
        DAT_00249074 = DAT_002490d8[0];
        DAT_0024909c = DAT_00249118[0];
        DAT_00249090 = DAT_002490e8[0];
        DAT_00249094 = DAT_002490f8[0];
        DAT_00249098 = DAT_00249108[0];
    }

    if (skipSharedPrep == 0) {
        gfxWaitFrameDmaMask_Metropolis(1);
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
    }

    postCallbacks = (void (**)(void))DAT_002480d0;
    if (postCallbacks[viewSlot] != (void *)0) {
        postCallbacks[viewSlot]();
    }
}

/* splitScreenRenderMultiplayerViews_Metropolis  0x00438710  1436 bytes / 359 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by levelMainFrameLoop_Metropolis
 *
 * ## MULTIPLAYER SPLIT-SCREEN VIEWPORT DISPATCHER
 *
 * Dispatches 2-player, 3-player, or 4-player viewport rendering passes ordered by frame age.
 * Manages screen divider borders via renderDrawSolidRect_Metropolis, triggers UI render passes,
 * and steps multiplayer gameplay update loops.
 */
void splitScreenRenderMultiplayerViews_Metropolis(void)
{
    int rankedSlots[4];
    int halfH;

    DAT_002490dc = DAT_00249074 + 0x80000;
    DAT_002490a0 = 0x8000;
    DAT_002490d8[0] = DAT_00249074;

    DAT_002480c0[0] = (void *)0x00438278;
    DAT_002480c0[1] = (void *)splitScreenSelectViewSlot1_Metropolis;
    DAT_002480c0[2] = (void *)splitScreenSelectViewSlot2_Metropolis;
    DAT_002480c0[3] = (void *)splitScreenSelectViewSlot3_Metropolis;

    DAT_002480d0[0] = (void *)0;
    DAT_002480d0[1] = (void *)0;
    DAT_002480d0[2] = (void *)0;
    DAT_002480d0[3] = (void *)0;

    gfxWaitFrameDmaMask_Metropolis(1);
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    DAT_00242b80 = 1;

    do {
        if (DAT_002412a8 != 0 || DAT_00242a94 == 0) {
            return;
        }

        DAT_00240380 += (unsigned long long)DAT_10000800;
        DAT_10000800 = 0;
        DAT_0024129c = 1;

        func_0x00193680();
        renderFlushClipVolumeQueue_Metropolis();
        DAT_00248044 = 0xBF;

        if (DAT_00242a94 == 2) {
            splitScreenRankViewSlotsByFrameAge_Metropolis(3, rankedSlots);
            splitScreenRenderViewSlot_Metropolis(rankedSlots[0], rankedSlots[0] + 3, 1, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(rankedSlots[1], rankedSlots[1] + 3, 0, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(rankedSlots[2], rankedSlots[2] + 3, 0, 1);
        } else if (DAT_00242a94 == 1) {
            splitScreenRankViewSlotsByFrameAge_Metropolis(2, rankedSlots);
            splitScreenRenderViewSlot_Metropolis(rankedSlots[0], rankedSlots[0] + 1, 1, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(rankedSlots[1], rankedSlots[1] + 1, 0, 1);
        } else {
            splitScreenRankViewSlotsByFrameAge_Metropolis(4, rankedSlots);
            splitScreenRenderViewSlot_Metropolis(rankedSlots[0], rankedSlots[0] + 6, 1, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(rankedSlots[1], rankedSlots[1] + 6, 0, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(rankedSlots[2], rankedSlots[2] + 6, 0, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(rankedSlots[3], rankedSlots[3] + 6, 0, 1);
        }

        effectClearQueuedScreenSprites_Metropolis();
        renderApplyViewportLayout_Metropolis(0);
        renderEmitBaseVu1GsState_Metropolis();
        vaVU0_addGSRegister_Metropolis(0x47, 0x33001);

        halfH = DAT_00240484 >> 1;
        if (DAT_00242a94 == 1) {
            renderDrawSolidRect_Metropolis(0, halfH, 0x155, 0x200);
            renderDrawSolidRect_Metropolis(halfH, DAT_00240484, 0, 0xAA);
            renderDrawSolidRect_Metropolis(halfH - 1, halfH, 0, 0x200);
        } else if (DAT_00242a94 == 2) {
            renderDrawSolidRect_Metropolis(halfH, DAT_00240484, 0x100, 0x200);
            renderDrawSolidRect_Metropolis(0, DAT_00240484, 0xFF, 0x100);
            renderDrawSolidRect_Metropolis(halfH - 1, halfH, 0, 0x200);
        } else {
            renderDrawSolidRect_Metropolis(0, DAT_00240484, 0xFF, 0x100);
            renderDrawSolidRect_Metropolis(halfH - 1, halfH, 0, 0x200);
        }

        vaSetupGifPaging_Metropolis(0);
        if (!vaModeIsPendingChange_Metropolis(3)) {
            vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
            fontInvalidateGsTextureCache_Metropolis();
            uiEngineRenderSelectedGroup_Metropolis(4);
        }
        vaDoGifPaging_Metropolis();

        gfxWaitFrameDmaMask_Metropolis(1);
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
        vaModeTickPostChangeCooldown_Metropolis();

        splitScreenRenderGameplayPass_Metropolis();
        if (DAT_002412a0 != (int *)0 && *DAT_002412a0 > 2) {
            DAT_00242b80 ^= 1;
        }

        effectClearQueuedScreenSprites_Metropolis();
        {
            int cycleLimit = (DAT_001a5990 != 0) ? 0x2D00 : 0x2580;
            if ((int)DAT_10000800 < cycleLimit) {
                func_0x00139e08(0);
            }
        }

        splitScreenRenderGameplayPass_Metropolis();
        if (DAT_002412a0 != (int *)0 && *DAT_002412a0 >= 3) {
            DAT_00242b80 ^= 1;
        }
    } while (1);
}
