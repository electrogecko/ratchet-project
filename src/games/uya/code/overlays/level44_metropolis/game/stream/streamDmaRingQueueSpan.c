// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

#include "metropolis_stream_dma_ring.h"

extern int streamDmaRingRetirePendingSpans_Metropolis(Ring *ring, Span *span);

int streamDmaRingQueueSpan_Metropolis(Ring *ring, Span *span)
{
    int ok = 0;

    func_1262A0(ring->semaphore);
    if (ring->activeSpans < ring->numSpans) {
        streamDmaRingRetirePendingSpans_Metropolis(ring, span);
        /* Two negative timestamps retire overlaps without adding an entry. */
        if (span->a >= 0 || span->b >= 0) {
            ring->spans[ring->headSpan].a = span->a;
            ring->spans[ring->headSpan].b = span->b;
            ring->spans[ring->headSpan].off = span->off;
            ring->spans[ring->headSpan].len = span->len;
            ring->headSpan = (ring->headSpan + 1) % ring->numSpans;
            ring->activeSpans++;
        }
        ok = 1;
    }
    func_126280(ring->semaphore);
    return ok;
}
