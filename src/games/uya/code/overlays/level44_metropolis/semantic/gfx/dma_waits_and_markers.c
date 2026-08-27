/* Scalar DMA waits, terrain flush wrapper, and frame markers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern void *g_gfxTerrainScratchFlags_Metropolis;                        /* 0x240470 */
extern void gfxClearTerrainScratchFlags_Metropolis(void *flags);         /* 0x4bd8e8 */
extern void gfxEmitWorldGifStatePacket_Metropolis(void);                 /* 0x4c1720 */

/* gfxWaitTerrainDmaChannel  10 instructions
 * contract : (channelBase) -> void; polls channelBase-0x2c00 until status bit 0x100 clears
 * confidence: high -- hardware address, mask, loop shape, and return delay-slot side effect are proven
 * matchable: NO -- hand-written assembly overwrites `$ra` with 0x70000000 in the `jr $ra` delay slot
 * risks    : a permanently busy channel spins forever; channelBase is unchecked
 *
 * The return jump consumes the old `$ra`, then its delay slot writes 0x70000000 into `$ra`. This does
 * not change the immediate destination but is observable to the caller and has no C expression.
 */
void gfxWaitTerrainDmaChannel_Metropolis(void *channelBase)
{
    volatile unsigned int *status =
        (volatile unsigned int *)((unsigned char *)channelBase - 0x2C00);
    while ((*status & 0x100) != 0) {
    }
}
/* gfxWaitTerrainCompactionDma  10 instructions
 * contract : (channelBase) -> void; polls channelBase-0x2c00 until status bit 0x100 clears
 * confidence: high -- hardware address, mask, loop, and ordinary null return delay slot are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a permanently busy channel spins forever; channelBase is unchecked
 *
 * Despite an identical polling body, this is not byte-identical to the terrain-channel helper:
 * its return delay slot is a nop and leaves `$ra` intact.
 */
void gfxWaitTerrainCompactionDma_Metropolis(void *channelBase)
{
    volatile unsigned int *status =
        (volatile unsigned int *)((unsigned char *)channelBase - 0x2C00);
    while ((*status & 0x100) != 0) {
    }
}

/* gfxFlushTerrainKickAndGifState  11 instructions
 * contract : () -> void; clears terrain scratch flags then emits the world GIF-state packet
 * confidence: high -- global argument and two-call order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both callees own their packet/cursor side effects
 */
void gfxFlushTerrainKickAndGifState_Metropolis(void)
{
    gfxClearTerrainScratchFlags_Metropolis(g_gfxTerrainScratchFlags_Metropolis);
    gfxEmitWorldGifStatePacket_Metropolis();
}

/* gfxEmitFrameSectionMarker  13 instructions
 * contract : (marker) -> void; appends a four-word marker tag to the live GIF stream
 * confidence: high -- 0x90000000 bias, publication-before-writes order, word layout, and return delay-slot store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor is unconditionally dereferenced; marker addition wraps modulo 32 bits
 *
 * Cursor +0x10 is published before any packet word is written. The marker occupies word zero; words
 * three, one, and two are then zeroed in that retail order, with word two stored in the return delay slot.
 */
void gfxEmitFrameSectionMarker_Metropolis(unsigned int marker)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    g_renderGifPacketCursor_Metropolis = packet + 4;
    packet[0] = marker + 0x90000000;
    packet[3] = 0;
    packet[1] = 0;
    packet[2] = 0;
}
