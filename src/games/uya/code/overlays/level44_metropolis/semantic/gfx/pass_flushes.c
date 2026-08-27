/* World, dynamic-model, and terrain pass-chain finalization (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern unsigned int *g_gfxWorldPassTag_Metropolis;                      /* 0x248f90 */
extern int g_gfxWorldPassPeak_Metropolis;                               /* 0x248f94 */
extern unsigned int *g_gfxDynamicPassTag_Metropolis;                    /* 0x248fb0 */
extern unsigned int *g_gfxDynamicPassTail_Metropolis;                   /* 0x248fb4 */
extern unsigned int *g_gfxTerrainPassTag_Metropolis;                    /* 0x24904c */
extern int g_gfxTerrainPassPeak_Metropolis;                             /* 0x249054 */
extern unsigned int g_gfxPagingState_Metropolis;                        /* 0x240470 */
extern unsigned int g_gfxPagingStateSource_Metropolis;                  /* 0x240474 */
extern int gfxDrawWorldGeometryBuckets_Metropolis(unsigned int pagingState);
extern void gfxBuildDynamicModelPassPackets_Metropolis(void);
extern void gfxBuildTerrainVisibilityScratch_Metropolis(void);
extern int gfxBuildAndSubmitTerrainVisibilityDma_Metropolis(unsigned int pagingState);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

static void emitNextTag(unsigned int *tag, unsigned int *target)
{
    tag[0] = 0x20000000;
    tag[1] = (unsigned int)target;
    tag[2] = 0;
    tag[3] = 0;
}

/* gfxFlushWorldGeometryDmaChain  66 instructions
 * contract : () -> void; closes the world pass as a two-sided NEXT-tag chain around bucket/state packets
 * confidence: high -- reservation order, root/tail backpatch targets, draw argument/result, GIF state, and peak update are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor/tag pointers are unchecked; bucket drawing is a separate hand-written reconstruction
 */
void gfxFlushWorldGeometryDmaChain_Metropolis(void)
{
    unsigned int *tail = g_renderGifPacketCursor_Metropolis;
    int emitted;

    g_renderGifPacketCursor_Metropolis += 4;
    emitNextTag(g_gfxWorldPassTag_Metropolis, g_renderGifPacketCursor_Metropolis);
    emitted = gfxDrawWorldGeometryBuckets_Metropolis(g_gfxPagingState_Metropolis);
    gfxEmitWorldGifStatePacket_Metropolis();
    if (g_gfxWorldPassPeak_Metropolis < emitted)
        g_gfxWorldPassPeak_Metropolis = emitted;
    emitNextTag(g_renderGifPacketCursor_Metropolis, g_gfxWorldPassTag_Metropolis + 4);
    g_renderGifPacketCursor_Metropolis += 4;
    emitNextTag(tail, g_renderGifPacketCursor_Metropolis);
}

/* gfxFlushDynamicModelPass  70 instructions
 * contract : () -> void; closes the dynamic pass as a two-sided NEXT-tag chain and restores paging state
 * confidence: high -- tail capture, root/tail backpatches, builder/state calls, cursor order, and final state copy are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the packet builder is an architectural VU/COP2 decline; all packet pointers are unchecked
 */
void gfxFlushDynamicModelPass_Metropolis(void)
{
    g_gfxDynamicPassTail_Metropolis = g_renderGifPacketCursor_Metropolis;
    g_renderGifPacketCursor_Metropolis += 4;
    emitNextTag(g_gfxDynamicPassTag_Metropolis, g_renderGifPacketCursor_Metropolis);
    gfxBuildDynamicModelPassPackets_Metropolis();
    gfxEmitWorldGifStatePacket_Metropolis();
    emitNextTag(g_renderGifPacketCursor_Metropolis, g_gfxDynamicPassTag_Metropolis + 4);
    g_renderGifPacketCursor_Metropolis += 4;
    emitNextTag(g_gfxDynamicPassTail_Metropolis, g_renderGifPacketCursor_Metropolis);
    g_gfxPagingState_Metropolis = g_gfxPagingStateSource_Metropolis;
}

/* gfxFlushTerrainRenderDma  67 instructions
 * contract : () -> void; closes the terrain pass around visibility/state packets and records its peak emission count
 * confidence: high -- reservation, scratch/build order, draw argument/result, both backpatches, and peak update are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scratch construction is a VU/COP2 decline and visibility submission is hand-written; pointers are unchecked
 */
void gfxFlushTerrainRenderDma_Metropolis(void)
{
    unsigned int *tail = g_renderGifPacketCursor_Metropolis;
    int emitted;

    g_renderGifPacketCursor_Metropolis += 4;
    emitNextTag(g_gfxTerrainPassTag_Metropolis, g_renderGifPacketCursor_Metropolis);
    gfxBuildTerrainVisibilityScratch_Metropolis();
    emitted = gfxBuildAndSubmitTerrainVisibilityDma_Metropolis(g_gfxPagingState_Metropolis);
    gfxEmitWorldGifStatePacket_Metropolis();
    if (g_gfxTerrainPassPeak_Metropolis < emitted)
        g_gfxTerrainPassPeak_Metropolis = emitted;
    emitNextTag(g_renderGifPacketCursor_Metropolis, g_gfxTerrainPassTag_Metropolis + 4);
    g_renderGifPacketCursor_Metropolis += 4;
    emitNextTag(tail, g_renderGifPacketCursor_Metropolis);
}
