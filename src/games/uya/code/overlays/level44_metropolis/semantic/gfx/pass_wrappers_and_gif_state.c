/* Small render-pass wrappers, dispatch, and fixed GIF-state references (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned int *g_gfxWorldPassTag_Metropolis;                       /* 0x248f90 */
extern unsigned int *g_gfxDynamicPassTag_Metropolis;                     /* 0x248fb0 */
extern unsigned int g_gfxPagingState_Metropolis;                         /* 0x240470 */
extern unsigned int g_gfxPagingStateSource_Metropolis;                   /* 0x240474 */
extern int g_gfxPagingCounter_Metropolis;                                /* 0x24807c */
extern unsigned char *g_renderWorldContext_Metropolis;                   /* 0x248fa0 */
extern float *g_gfxTerrainPlayerTransforms_Metropolis;                   /* 0x244f30 */
extern unsigned char g_gfxWorldGifState_Metropolis[];                    /* 0x244730 */
extern unsigned char g_gfxDefaultGifState_Metropolis[];                  /* 0x244200 */
extern unsigned char g_gfxExtendedGifState_Metropolis[];                 /* 0x244230 */
extern void func_0x001264e0(int mode);
extern void gfxBuildWorldGeometryScratchContext_Metropolis(void);
extern void memOrBlock16_Metropolis(void *dst, int value, int bytes);     /* 0x451e98 */
extern void gfxFlushWorldGeometryDmaChain_Metropolis(void);
extern void gfxDrawDynamicModelOpaqueList_Metropolis(void *modelList);
extern void gfxDrawDynamicModelAlphaList_Metropolis(void *modelList);
extern void matrixInitScaled4x4_Metropolis(float scale, float *matrix);  /* 0x4526e0 */

/* gfxRenderWorldGeometryPass  26 instructions
 * contract : () -> void; reserves a root tag, resets paging state, builds world scratch, marks bucket memory, and flushes
 * confidence: high -- root pointer, 64-byte reservation, state copy, call arguments, and order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scratch construction is an architectural VU/COP2 decline but the scalar orchestration is exact
 */
void gfxRenderWorldGeometryPass_Metropolis(void)
{
    g_gfxWorldPassTag_Metropolis = g_renderGifPacketCursor_Metropolis;
    g_renderGifPacketCursor_Metropolis += 16;
    g_gfxPagingState_Metropolis = g_gfxPagingStateSource_Metropolis;
    func_0x001264e0(0);
    gfxBuildWorldGeometryScratchContext_Metropolis();
    memOrBlock16_Metropolis((void *)0x2B4D60, 0x3200, 0x40);
    gfxFlushWorldGeometryDmaChain_Metropolis();
}
/* gfxBeginDynamicModelPass  28 instructions
 * contract : () -> void; reserves a root tag, resets paging state, and clears one 64-bit lane per dynamic bucket
 * confidence: high -- 64-byte reservation, signed positive gate, 16-byte stride, eight-byte clear, and live base reload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : world context and bucket array pointer are unguarded
 *
 * Each record is 16 bytes but only its first eight bytes are cleared. The retail loop reloads the
 * bucket-array pointer from context +0x10 on the branch-likely continuation.
 */
void gfxBeginDynamicModelPass_Metropolis(void)
{
    int count;
    int i;

    g_gfxDynamicPassTag_Metropolis = g_renderGifPacketCursor_Metropolis;
    g_renderGifPacketCursor_Metropolis += 16;
    g_gfxPagingState_Metropolis = g_gfxPagingStateSource_Metropolis;
    g_gfxPagingCounter_Metropolis = 0;
    count = *(short *)(g_renderWorldContext_Metropolis + 0x0C);
    for (i = 0; i < count; ++i) {
        unsigned char *records = *(unsigned char **)(g_renderWorldContext_Metropolis + 0x10);
        *(unsigned long long *)(records + i * 16) = 0;
    }
}

/* gfxDispatchDynamicModelDraw  23 instructions
 * contract : (modelIndex) -> void; dispatches one model list to opaque or alpha drawing from flag bit zero
 * confidence: high -- signed upper-bound-only test, table offset, halfword flag, and calls are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative indices pass the signed test and index before the list table; selected pointers are unchecked
 */
void gfxDispatchDynamicModelDraw_Metropolis(int modelIndex)
{
    if (modelIndex < *(short *)(g_renderWorldContext_Metropolis + 6)) {
        void *modelList = *(void **)(g_renderWorldContext_Metropolis + 0x20 + modelIndex * 4);
        if ((*(unsigned short *)((unsigned char *)modelList + 2) & 1) == 0)
            gfxDrawDynamicModelOpaqueList_Metropolis(modelList);
        else
            gfxDrawDynamicModelAlphaList_Metropolis(modelList);
    }
}

/* gfxResetTerrainPlayerTransforms  19 instructions
 * contract : () -> void; initializes exactly four 64-byte player matrices to identity scale one
 * confidence: high -- count, stride, pointer live reload, scale, and helper ABI are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : matrix base pointer is unchecked
 */
void gfxResetTerrainPlayerTransforms_Metropolis(void)
{
    int i;
    for (i = 0; i < 4; ++i)
        matrixInitScaled4x4_Metropolis(1.0f, g_gfxTerrainPlayerTransforms_Metropolis + i * 16);
}

/* gfxEmitWorldGifStatePacket  23 instructions
 * contract : () -> void; queues the three-qword world GIF-state block
 * confidence: high -- reference address, tag words, zero word, and cursor publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor is unguarded
 */
void gfxEmitWorldGifStatePacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x30000003; packet[1] = (unsigned int)g_gfxWorldGifState_Metropolis;
    packet[2] = 0; packet[3] = 0x50000003;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* gfxEmitDefaultGifStatePacket  23 instructions
 * contract : () -> void; queues the three-qword default GIF-state block
 * confidence: high -- reference address, tag words, zero word, and cursor publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor is unguarded
 */
void gfxEmitDefaultGifStatePacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x30000003; packet[1] = (unsigned int)g_gfxDefaultGifState_Metropolis;
    packet[2] = 0; packet[3] = 0x50000003;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* gfxEmitExtendedGifStatePacket  23 instructions
 * contract : () -> void; queues the four-qword extended GIF-state block
 * confidence: high -- reference address, tag words, zero word, and cursor publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor is unguarded
 */
void gfxEmitExtendedGifStatePacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x30000004; packet[1] = (unsigned int)g_gfxExtendedGifState_Metropolis;
    packet[2] = 0; packet[3] = 0x50000004;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}
