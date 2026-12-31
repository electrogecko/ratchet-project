// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

#include "metropolis_stream_dma_ring.h"

int streamDmaRingPopSpan_Metropolis(Ring *ring, Span *result)
{
    u32 address = *(volatile u32 *)0x1000B410;
    u32 bits = *(volatile u32 *)0x10002020;
    int residual = ring->ipuBits & 127;
    int capacity = ring->numTags * 2048;
    int found = 0;
    int i, n, position, head;

    /* Discount queued quadwords before accounting for the byte offset. */
    address -= (((bits >> 16) & 3) + ((bits >> 8) & 15)) * 16;
    func_1262A0(ring->semaphore);
    result->a = -1;
    result->b = -1;
    position = (address + (residual >> 3) + capacity - ring->buf) % capacity;
    n = ring->activeSpans;
    head = ring->headSpan;
    for (i = 0; i < n && !found; i++) {
        int index = (head - n + ring->numSpans + i) % ring->numSpans;
        if ((position + capacity - ring->spans[index].off) % capacity < ring->spans[index].len) {
            found = 1;
            result->a = ring->spans[index].a;
            result->b = ring->spans[index].b;
            ring->spans[index].a = -1;
            ring->spans[index].b = -1;
            ring->activeSpans -= ring->activeSpans < 2 ? ring->activeSpans : 1;
        }
    }
    func_126280(ring->semaphore);
    return 1;
}
