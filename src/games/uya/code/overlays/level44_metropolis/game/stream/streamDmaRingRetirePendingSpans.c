// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

#include "metropolis_stream_dma_ring.h"

int streamDmaRingRetirePendingSpans_Metropolis(Ring *ring, Span *incoming)
{
    int index = (ring->headSpan - ring->activeSpans + ring->numSpans) % ring->numSpans;
    int capacity = ring->numTags * 2048;
    int more = 1;
    Span *span;

    if (ring->activeSpans > 0) {
        while (more && (span = &ring->spans[index])->len && incoming->len) {
            long empty = -1;
            int limit = -1;

            /* Keep the 64-bit span marker separate from the count limit. */
            __asm__ ("" : "+r"(empty));
            if ((span->off + capacity - incoming->off) % capacity < incoming->len) {
                int count = incoming->off + incoming->len - span->off;

                if (span->len < count)
                    count = span->len;
                span->off = (span->off + count) % capacity;
                span->len -= count;
                if (!span->len) {
                    if (span->a >= 0) {
                        span->a = empty;
                        span->b = empty;
                        span->off = 0;
                        span->len = 0;
                    }
                    {
                        int left = ring->activeSpans - 1;

                        if (left <= limit)
                            left = 0;
                        ring->activeSpans = left;
                    }
                }
            } else {
                more = 0;
            }
            index = (index + 1) % ring->numSpans;
        }
    }
    return 0;
}
