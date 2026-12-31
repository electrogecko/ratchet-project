// shelf-compile-profile: g8_opt_stack_noczd_eeas_loop6_keep_g8

#include "metropolis_stream_dma_ring.h"

extern u32 streamDmaRingPhysToSectorIndex_Metropolis(const unsigned char *, u32);
extern void streamWriteDmaChannel0Control_Metropolis(u32);
extern void streamWriteDmaChannel1Control_Metropolis(u32);
#define REG(addr) (*(volatile u32 *)(addr))

int streamDmaRingResumeIopDma_Metropolis(Ring *ring)
{
    /* Back up by the quadwords still buffered in the IPU. */
    u32 bits = ring->ipuBits & 127;
    u32 buffered = ((ring->ipuBits >> 16) & 3) + ((ring->ipuBits >> 8) & 15);
    u32 addr = ring->dma1Addr - buffered * 16;
    u32 tag = ring->dma1Tag;
    u32 count = ring->dma1Count + buffered;
    u32 control = ring->dma1Control | 0x100;
    int pos, next, offset;
    u32 end, current;
    int type;

    func_1262A0(ring->semaphore);
    if (addr < ring->buf) {
        /* The saved position wraps into the last sector. */
        count = (ring->buf - addr) / 16;
        addr += ring->numTags * 2048;
        tag = ring->tags & 0xfffffff;
        type = ring->dma1Addr == ring->buf || ring->dma1Addr == ring->buf + ring->numTags * 2048 ? 0 : 3;
        control = (ring->dma1Control & 0xfffffff) | (type << 28) | 0x100;
        offset = (ring->numTags - ring->start) % ring->numTags;
        if (offset < 0 || offset >= ring->used) {
            ring->start = ring->numTags - 1;
            ring->used++;
        }
    } else {
        pos = streamDmaRingPhysToSectorIndex_Metropolis((const unsigned char *)ring, ring->dma1Addr);
        next = streamDmaRingPhysToSectorIndex_Metropolis((const unsigned char *)ring, addr);
        if (pos != next) {
            register u32 bytes __asm__("$7") = pos * 2048;
            /* Resume the interrupted sector before following the saved tag. */
            count = (ring->buf + bytes - addr) / 16;
            current = ring->buf + (ring->dma1Addr - ring->buf) % (ring->numTags * 2048);
            end = ring->buf + ((ring->start + ring->used) % ring->numTags) * 2048;
            tag = (ring->tags + pos * 16) & 0xfffffff;
            type = current == end ? 0 : 3;
            control = (ring->dma1Control & 0xfffffff) | (type << 28) | 0x100;
            offset = (next + ring->numTags - ring->start) % ring->numTags;
            if (offset < 0 || offset >= ring->used) {
                ring->start = next;
                ring->used++;
            }
        }
    }

    if (ring->dma0Addr && ring->dma0Count) {
        REG(0x1000b010) = ring->dma0Addr;
        REG(0x1000b020) = ring->dma0Count;
        streamWriteDmaChannel0Control_Metropolis(ring->dma0Control | 0x100);
    }
    if (ring->used) {
        if ((int)REG(0x10002010) < 0)
            while ((int)REG(0x10002010) < 0) {}
        REG(0x10002000) = bits;
        if ((int)REG(0x10002010) < 0)
            while ((int)REG(0x10002010) < 0) {}
    }
    REG(0x1000b410) = addr;
    REG(0x1000b430) = tag;
    REG(0x1000b420) = count;
    if (ring->used)
        streamWriteDmaChannel1Control_Metropolis(control);
    REG(0x10002010) = ring->ipuControl;
    ring->active = 1;
    func_126280(ring->semaphore);
    return 1;
}
