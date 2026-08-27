/* Stream-reader span queue/callback adapters (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamQueuedSpan {
    long long first;          /* +0x00, -1 is a live sentinel */
    long long second;         /* +0x08, -1 is a live sentinel */
    int ringOffset;           /* +0x10 */
    int byteCount;            /* +0x14 */
} StreamQueuedSpan;

extern int streamDmaRingQueueSpan_Metropolis(void *ring, const StreamQueuedSpan *span); /* 0x4ce7d0 */
extern int streamDmaRingPopSpan_Metropolis(void *ring, StreamQueuedSpan *span);          /* 0x4ce8d8 */
extern unsigned char *g_streamReader_Metropolis;                                        /* 0x24928c */

#define STREAM_READER_DMA_RING    0x48
#define STREAM_READER_RING_BUFFER 0x48

/* streamReaderQueueSpan  64 bytes / 16 instructions
 * contract : (reader, first, second, sourceAddress, byteCount) -> queue result
 * confidence: high -- all five argument lanes and the complete 0x18-byte descriptor are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : meanings of the two signed 64-bit descriptor words remain intentionally neutral
 *
 * ## GHIDRA DROPPED A LIVE FIFTH ARGUMENT
 *
 * Retail stores `$a1/$a2` as two 64-bit words, stores `$a3 - *(reader+0x48)` at local `+0x10`,
 * and stores `$t0` at local `+0x14`. The last store is the descriptor byte count; omitting `$t0`
 * leaves the DMA queue with stack residue for a field it later consumes. The destination ring is
 * independently selected through global reader 0x24928c rather than derived from `reader`.
 */
int streamReaderQueueSpan_Metropolis(
    unsigned char *reader, long long first, long long second,
    int sourceAddress, int byteCount)
{
    StreamQueuedSpan span;

    span.first = first;
    span.second = second;
    span.ringOffset = sourceAddress
        - *(int *)(reader + STREAM_READER_RING_BUFFER);
    span.byteCount = byteCount;
    return streamDmaRingQueueSpan_Metropolis(
        g_streamReader_Metropolis + STREAM_READER_DMA_RING, &span);
}

/* streamReaderPopSpanCallback  72 bytes / 18 instructions
 * contract : (ignored, callbackState) -> int, always 1
 * confidence: high -- `$a1` preservation, callee arguments, copies, and fixed return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbackState's other fields and formal type are not established by this wrapper
 *
 * ## ONLY THE TWO 64-BIT WORDS ARE PUBLISHED
 *
 * The DMA-ring pop fills a local 0x18-byte descriptor, but this callback copies only local
 * `+0x00/+0x08` to callback-state `+0x08/+0x10`. Offset and byte-count fields are deliberately
 * discarded, the leading eight bytes of callback state remain untouched, and the pop result is
 * overwritten by the wrapper's unconditional one.
 */
int streamReaderPopSpanCallback_Metropolis(
    void *ignored, unsigned char *callbackState)
{
    StreamQueuedSpan span;

    (void)ignored;
    streamDmaRingPopSpan_Metropolis(
        g_streamReader_Metropolis + STREAM_READER_DMA_RING, &span);
    *(long long *)(callbackState + 0x08) = span.first;
    *(long long *)(callbackState + 0x10) = span.second;
    return 1;
}
