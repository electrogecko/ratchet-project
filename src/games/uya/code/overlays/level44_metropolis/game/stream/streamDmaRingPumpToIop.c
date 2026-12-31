// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

#include "metropolis_stream_dma_ring.h"

extern char D_00245920[];
extern void streamCopyAssertMessageNoop_Metropolis(void *);
extern void streamWriteDmaChannel1Control_Metropolis(u32);
extern u32 streamDmaRingPhysToSectorIndex_Metropolis(const unsigned char *, u32);
extern void streamBuildDmaTag_Metropolis(void *, u32, u32, u32);

int streamDmaRingPumpToIop_Metropolis(Ring *ring)
{
    int changed = 0;
    u32 control;
    int current, retired, count, next, prev, i, pos;
    func_1262A0(ring->semaphore);
    if (!ring->active) {
        streamCopyAssertMessageNoop_Metropolis(D_00245920);
        return 0;
    }
    streamWriteDmaChannel1Control_Metropolis(5);
    control = *(volatile u32 *)0x1000b400;
    current = streamDmaRingPhysToSectorIndex_Metropolis((const unsigned char *)ring, *(volatile u32 *)0x1000b410);

    /* Remove sectors already consumed, leaving partial input buffered. */
    retired = (current + ring->numTags - ring->start) % ring->numTags;
    ring->start = (ring->start + retired) % ring->numTags;
    ring->used -= retired;
    count = ring->write / 2048;
    ring->write -= count * 2048;
    next = (ring->start + ring->used) % ring->numTags;

    /* Reopen the old end tag and terminate the chain on the last new sector. */
    if (count > 0) {
        int last = ring->numTags - 1;
        prev = ((ring->start + ring->used) + last) % ring->numTags;
        streamBuildDmaTag_Metropolis((void *)(ring->tags + 16 * prev), ring->buf + 2048 * prev, 3, 128);
        changed = 1;
    }
    pos = next;
    for (i = 0; i < count; ++i) {
        int tag = i == count - 1 ? 0 : 3;
        streamBuildDmaTag_Metropolis((void *)(ring->tags + 16 * pos), ring->buf + 2048 * pos, tag, 128);
        pos = (pos + 1) % ring->numTags;
    }

    ring->used += count;
    if (ring->used) {
        if (changed) control = (control & 0xfffffff) | 0x30000000;
        streamWriteDmaChannel1Control_Metropolis(control | 0x100);
    }
    func_126280(ring->semaphore);
    return 1;
}
