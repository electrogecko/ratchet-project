/* Compact frame swap, IRQ, dynamic-model, terrain LOD/pass, and VU kick controls (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_gfxFrameDmaBufferBases_Metropolis[2];             /* 0x249148 */
extern int g_gfxFrameDmaBufferIndex_Metropolis;                          /* 0x24915c */
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                  /* 0x249158 */
extern unsigned int g_gfxFrameDmaReserveLow_Metropolis;                  /* 0x242aa0 */
extern unsigned int g_gfxFrameDmaReserveHigh_Metropolis;                 /* 0x242aa4 */
extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned int g_gfxFrameDmaBoundLow_Metropolis;                    /* 0x2481f0 */
extern unsigned int g_gfxFrameDmaBoundHigh_Metropolis;                   /* 0x2481f4 */
extern unsigned int g_gfxFrameDmaGuardBound_Metropolis;                  /* 0x2481f8 */
extern int g_gfxDmaHandler1_Metropolis;                                  /* 0x249168 */
extern int g_gfxDmaHandler15_Metropolis;                                 /* 0x24916c */
extern int g_gfxCurrentFrame_Metropolis;                                 /* 0x2412ac */
extern int g_gfxDynamicModelLastFrame_Metropolis;                        /* 0x249000 */
extern unsigned char *g_renderWorldContext_Metropolis;                   /* 0x248fa0 */
extern float g_renderProjectionBaseScale_Metropolis;                     /* 0x259a30 */
extern float g_gfxTerrainLodBase_Metropolis;                             /* 0x24902c */
extern float g_gfxTerrainLodFar_Metropolis;                              /* 0x249030 */
extern float g_gfxTerrainLodMid_Metropolis;                              /* 0x249034 */
extern float g_gfxTerrainLodNear_Metropolis;                             /* 0x249038 */
extern unsigned int g_gfxPagingState_Metropolis;                         /* 0x240470 */
extern unsigned int g_gfxPagingStateSource_Metropolis;                   /* 0x240474 */
extern unsigned int *g_gfxTerrainRootTag_Metropolis;                     /* 0x24904c */
extern float g_gfxCameraTranslation_Metropolis[];                        /* 0x249fc0 */
extern float g_gfxViewProduct_Metropolis[];                              /* 0x249ec0 */
extern unsigned char g_gfxTerrainTailTemplate_Metropolis[];              /* 0x244860 */

extern int func_0x00125f70(int channel, void *handler, int arg);         /* 0x125f70 */
extern void func_0x00126e38(int channel);                                /* 0x126e38 */
extern void DAT_004c1c48(void);
extern void LAB_004c1d48(void);
extern void gfxUpdateDynamicModelRotation_Metropolis(int modelIndex, int steps);
extern void gfxDispatchDynamicModelDraw_Metropolis(int modelIndex);
extern void gfxRebuildTerrainLodCurve_Metropolis(void);
extern void fastBusyWait_Metropolis(int cycles);
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long long value);
extern void func_0x001264e0(int mode);
extern void gfxBuildTerrainRenderBuckets_Metropolis(void);
extern void gfxFlushTerrainKickAndGifState_Metropolis(void);
extern void gfxCompactTerrainRenderBuckets_Metropolis(void);
extern void gfxKickVu1Microprogram_Metropolis(unsigned int address);
extern void gfxEmitTerrainBucketDma_Metropolis(void);
extern void gfxEmitTerrainPostBucketDma_Metropolis(void);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);
extern void matrixInitIdentity4x4_Metropolis(float *matrix);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void matrixMultiply4x4_Metropolis(float *out, const float *left, const float *right);
extern void metropolisRecoveredDirectCall_004c1498(int id, const void *data, int qwords);
extern void metropolisRecoveredDirectCall_004b8c48(void);
extern void gfxFlushTerrainRenderDma_Metropolis(void);
extern void memOrBlock16_Metropolis(void *dst, int value, int bytes);

/* gfxSwapFrameDmaBuffer  32 instructions
 * contract : () -> void; toggles the active index as 1-index, switches the cursor, and derives aligned bounds
 * confidence: high -- arithmetic toggle, unchecked indexing, alignment, publication order, and delay-slot bound store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a corrupted index does not normalize; `1-index` can select outside the two-entry array
 */
void gfxSwapFrameDmaBuffer_Metropolis(void)
{
    unsigned int alignedEnd;
    g_gfxFrameDmaBufferIndex_Metropolis = 1 - g_gfxFrameDmaBufferIndex_Metropolis;
    alignedEnd =
        ((unsigned int)g_gfxFrameDmaBufferBases_Metropolis[g_gfxFrameDmaBufferIndex_Metropolis] +
         g_gfxFrameDmaBufferSize_Metropolis) & 0xFFFFE000;
    g_gfxFrameDmaBoundLow_Metropolis = alignedEnd - g_gfxFrameDmaReserveLow_Metropolis;
    g_renderGifPacketCursor_Metropolis =
        g_gfxFrameDmaBufferBases_Metropolis[g_gfxFrameDmaBufferIndex_Metropolis];
    g_gfxFrameDmaBoundHigh_Metropolis = alignedEnd - g_gfxFrameDmaReserveHigh_Metropolis;
    g_gfxFrameDmaGuardBound_Metropolis = g_gfxFrameDmaBoundLow_Metropolis - 0x2000;
}
/* gfxInstallDmaInterruptHandlers  36 instructions
 * contract : () -> void; installs channel 1/15 handlers and enables channel 1 only when both stored IDs are zero
 * confidence: high -- joint zero gate, inverted status acknowledgment, handler arguments, stores, and enable call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : one nonzero ID suppresses repair of the missing peer
 */
void gfxInstallDmaInterruptHandlers_Metropolis(void)
{
    volatile unsigned int *dmaStatus = (volatile unsigned int *)0x1000E010;
    if (g_gfxDmaHandler1_Metropolis == 0 && g_gfxDmaHandler15_Metropolis == 0) {
        if ((*dmaStatus & 0x20000) == 0) *dmaStatus = 0x20000;
        g_gfxDmaHandler1_Metropolis = func_0x00125f70(1, DAT_004c1c48, 0);
        g_gfxDmaHandler15_Metropolis = func_0x00125f70(15, LAB_004c1d48, 0);
        func_0x00126e38(1);
    }
}

/* gfxUpdateAndDrawDynamicModels  38 instructions
 * contract : () -> void; advances and draws every current dynamic model using at most two elapsed steps
 * confidence: high -- signed delta, upper-only clamp, positive count gate, live count reload, call order, and final frame store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative frame deltas are forwarded unchanged; context is unchecked
 */
void gfxUpdateAndDrawDynamicModels_Metropolis(void)
{
    int steps = g_gfxCurrentFrame_Metropolis - g_gfxDynamicModelLastFrame_Metropolis;
    int i;
    if (steps > 2) steps = 2;
    for (i = 0; i < *(short *)(g_renderWorldContext_Metropolis + 6); ++i) {
        gfxUpdateDynamicModelRotation_Metropolis(i, steps);
        gfxDispatchDynamicModelDraw_Metropolis(i);
    }
    g_gfxDynamicModelLastFrame_Metropolis = g_gfxCurrentFrame_Metropolis;
}

/* gfxUpdateTerrainLodDistances  44 instructions
 * contract : (forceDefaultScale) -> void; clamps projection-derived LOD scale to [1,4] unless forced to one
 * confidence: high -- comparison inclusivity, NaN behavior, force order, distance multipliers, and rebuild call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : base projection division is unguarded
 */
void gfxUpdateTerrainLodDistances_Metropolis(int forceDefaultScale)
{
    float scale = 1.0f;
    float ratio = 0.62f / g_renderProjectionBaseScale_Metropolis;
    if (ratio >= 1.0f) scale = ratio;
    if (scale > 4.0f) scale = 4.0f;
    if (forceDefaultScale != 0) scale = 1.0f;
    g_gfxTerrainLodMid_Metropolis = g_gfxTerrainLodBase_Metropolis * 4.0f * scale;
    g_gfxTerrainLodFar_Metropolis = g_gfxTerrainLodBase_Metropolis * 6.0f * scale;
    g_gfxTerrainLodNear_Metropolis =
        (g_gfxTerrainLodBase_Metropolis + g_gfxTerrainLodBase_Metropolis) * scale;
    gfxRebuildTerrainLodCurve_Metropolis();
}

/* gfxKickVu1Microprogram  47 instructions
 * contract : (address) -> void; waits for VU1 idle, writes kick registers, then waits for completion
 * confidence: high -- both volatile polls, wait quantum, address mask, register order, status word, and post-kick do-loop are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : either busy phase can spin forever
 */
void gfxKickVu1Microprogram_Metropolis(unsigned int address)
{
    volatile unsigned int *status = (volatile unsigned int *)0x10008000;
    volatile unsigned int *control = (volatile unsigned int *)0x10008020;
    volatile unsigned int *start = (volatile unsigned int *)0x10008030;
    while ((*status & 0x100) != 0) fastBusyWait_Metropolis(0x10);
    *control = 0;
    *start = address & 0x0FFFFFFF;
    *status = 0x145;
    do {
        fastBusyWait_Metropolis(0x10);
    } while ((*status & 0x100) != 0);
}

/* gfxRenderTerrainPass  43 instructions
 * contract : () -> void; builds, compacts, submits, and closes the complete terrain DMA pass
 * confidence: high -- GS state, paging resets, call order, both VU kicks, 32-byte tail copy, and cursor advance are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : several inner builders are hand-written or architectural declines; this scalar orchestration remains exact
 */
void gfxRenderTerrainPass_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x47, 0x5340B);
    g_gfxPagingState_Metropolis = g_gfxPagingStateSource_Metropolis;
    func_0x001264e0(0);
    gfxBuildTerrainRenderBuckets_Metropolis();
    gfxFlushTerrainKickAndGifState_Metropolis();
    func_0x001264e0(0);
    gfxCompactTerrainRenderBuckets_Metropolis();
    gfxKickVu1Microprogram_Metropolis(0x1159B0);
    gfxEmitTerrainBucketDma_Metropolis();
    gfxEmitTerrainPostBucketDma_Metropolis();
    gfxKickVu1Microprogram_Metropolis(0x100AE0);
    memCopyBlock16_Metropolis(
        g_renderGifPacketCursor_Metropolis, g_gfxTerrainTailTemplate_Metropolis, 0x20);
    g_renderGifPacketCursor_Metropolis =
        (unsigned int *)((unsigned char *)g_renderGifPacketCursor_Metropolis + 0x20);
}

/* gfxBeginTerrainRenderPass  52 instructions
 * contract : () -> void; reserves a root tag, builds two matrix packets, runs terrain preparation, flushes, and marks bucket memory
 * confidence: high -- reservation, matrix construction, packet IDs, call order, marker arguments, and addresses are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the recovered terrain-preparation callee contains the deeper hand-written logic
 */
void gfxBeginTerrainRenderPass_Metropolis(void)
{
    float matrix[16];
    g_gfxTerrainRootTag_Metropolis = g_renderGifPacketCursor_Metropolis;
    g_renderGifPacketCursor_Metropolis += 16;
    g_gfxPagingState_Metropolis = g_gfxPagingStateSource_Metropolis;
    matrixInitIdentity4x4_Metropolis(matrix);
    vecScale_Metropolis(-1024.0f, matrix + 12, g_gfxCameraTranslation_Metropolis);
    matrix[15] = 1.0f;
    matrixMultiply4x4_Metropolis(matrix, g_gfxViewProduct_Metropolis, matrix);
    metropolisRecoveredDirectCall_004c1498(5, matrix, 4);
    metropolisRecoveredDirectCall_004c1498(0x14D, matrix, 4);
    func_0x001264e0(0);
    metropolisRecoveredDirectCall_004b8c48();
    gfxFlushTerrainRenderDma_Metropolis();
    memOrBlock16_Metropolis((void *)0x2B6800, 0x3000, 0x40);
}
