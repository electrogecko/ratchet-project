/* DMA-ring completed-span pop (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamDmaSpanRecord {
    long long word0;
    long long word1;
    int offset;
    int byteCount;
} StreamDmaSpanRecord;

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */

#define DMA_RING_BUFFER          0x00
#define DMA_RING_SECTOR_COUNT    0x08
#define DMA_RING_SAVED_IOP_2020  0x38
#define DMA_RING_LOCK            0x40
#define DMA_RING_SPAN_TABLE      0x50
#define DMA_RING_SPAN_CAPACITY   0x54
#define DMA_RING_SPAN_COUNT      0x58
#define DMA_RING_SPAN_WRITE      0x5C

#define DMA1_MADR   (*(volatile unsigned int *)0x1000B410)
#define IOP_DMA_AUX (*(volatile unsigned int *)0x10002020)

/* streamDmaRingPopSpan  404 bytes / 101 instructions
 * contract : (ring, outSpan) -> int, always one; sentinel words indicate no completed span
 * confidence: high -- hardware-position normalization, oldest-first scan, partial clear, and count clamp are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : volatile C captures MMIO sampling order but is not a byte-exact platform-codegen claim
 *
 * ## SUCCESS IS REPORTED EVEN WHEN NOTHING IS POPPED
 *
 * Before locking, retail samples channel-one MADR, current DMA auxiliary bits, and the saved +0x38
 * value. Under the lock it writes only the first 16 output bytes to `{-1,-1}`; output offset and
 * byte count remain untouched unless the caller had initialized them separately.
 *
 * Records are searched oldest first. A record completes when the circular distance from its
 * offset to the adjusted live DMA position is below its byte count. On a match only its two
 * protocol words are copied and cleared; its offset/count fields remain stale. The live queue
 * count is reduced by `min(count,1)`, which also clamps a negative count to zero. The function
 * always returns one, so callers must inspect the sentinel words to distinguish a miss.
 */
int streamDmaRingPopSpan_Metropolis(
    unsigned char *ring, StreamDmaSpanRecord *outSpan)
{
    unsigned int savedAux = *(unsigned int *)(ring + DMA_RING_SAVED_IOP_2020);
    unsigned int ringBytes = *(unsigned int *)(ring + DMA_RING_SECTOR_COUNT) * 0x800u;
    unsigned int liveMadr = DMA1_MADR;
    unsigned int liveAux = IOP_DMA_AUX;
    unsigned int adjustedMadr =
        liveMadr - (((liveAux >> 16) & 3u) + ((liveAux >> 8) & 0xFu)) * 0x10u;
    unsigned int normalizedPosition;
    int initialCount;
    int writeIndex;
    int found = 0;
    int i;

    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    outSpan->word0 = -1;
    outSpan->word1 = -1;

    normalizedPosition =
        (adjustedMadr + ((savedAux & 0x7Fu) >> 3) + ringBytes -
         *(unsigned int *)(ring + DMA_RING_BUFFER)) % ringBytes;
    initialCount = *(int *)(ring + DMA_RING_SPAN_COUNT);
    writeIndex = *(int *)(ring + DMA_RING_SPAN_WRITE);

    for (i = 0; i < initialCount && !found; ++i) {
        int capacity = *(int *)(ring + DMA_RING_SPAN_CAPACITY);
        int index = (writeIndex - initialCount + capacity + i) % capacity;
        StreamDmaSpanRecord *record =
            *(StreamDmaSpanRecord **)(ring + DMA_RING_SPAN_TABLE) + index;
        int distance =
            (int)(normalizedPosition + ringBytes - record->offset) % (int)ringBytes;

        if (distance < record->byteCount) {
            int liveCount;
            int decrement;

            found = 1;
            outSpan->word0 = record->word0;
            outSpan->word1 = record->word1;
            record->word0 = -1;
            record->word1 = -1;

            liveCount = *(int *)(ring + DMA_RING_SPAN_COUNT);
            decrement = liveCount;
            if (liveCount > 1)
                decrement = 1;
            *(int *)(ring + DMA_RING_SPAN_COUNT) = liveCount - decrement;
        }
    }

    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
    return 1;
}
