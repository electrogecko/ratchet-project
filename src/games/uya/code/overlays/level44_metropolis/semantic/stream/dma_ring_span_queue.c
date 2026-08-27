/* DMA-ring pending-span retirement and queueing (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamDmaSpanRecord {
    long long word0;
    long long word1;
    int offset;
    int byteCount;
} StreamDmaSpanRecord;

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */

#define DMA_RING_SECTOR_COUNT 0x08
#define DMA_RING_LOCK         0x40
#define DMA_RING_SPAN_TABLE   0x50
#define DMA_RING_SPAN_CAPACITY 0x54
#define DMA_RING_SPAN_COUNT   0x58
#define DMA_RING_SPAN_WRITE   0x5C

/* streamDmaRingRetirePendingSpans  304 bytes / 76 instructions
 * contract : (ring, incomingSpan) -> int, always zero; mutates overlapping queued records
 * confidence: high -- oldest-index math, overlap test, partial consumption, sentinel path, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : signed remainder assumes the same nonnegative runtime invariants as retail
 *
 * ## RETIREMENT ALWAYS RETURNS ZERO, EVEN AFTER SUCCESSFUL MUTATION
 *
 * Starting at `(write-count+capacity)%capacity`, retail walks nonempty records while the incoming
 * byte count remains nonzero. A record is consumed only when its circular distance from incoming
 * offset is below incoming byte count. Consumption is capped by the record's own count and advances
 * its offset modulo total ring bytes.
 *
 * When a record reaches zero, count is decremented even if `word0` is negative. Nonnegative records
 * are cleared to `{-1,-1,0,0}`; negative-word0 records retain all fields, including zero count.
 * Failure to overlap, an empty next record, or any ordinary completion returns zero—the return is
 * not a success signal.
 */
int streamDmaRingRetirePendingSpans_Metropolis(
    unsigned char *ring, const StreamDmaSpanRecord *incoming)
{
    StreamDmaSpanRecord *table = *(StreamDmaSpanRecord **)(ring + DMA_RING_SPAN_TABLE);
    int capacity = *(int *)(ring + DMA_RING_SPAN_CAPACITY);
    int count = *(int *)(ring + DMA_RING_SPAN_COUNT);
    int index = (*(int *)(ring + DMA_RING_SPAN_WRITE) - count + capacity) % capacity;
    int ringBytes = *(int *)(ring + DMA_RING_SECTOR_COUNT) * 0x800;

    if (count > 0 && table[index].byteCount != 0) {
        int incomingBytes = incoming->byteCount;
        while (incomingBytes != 0) {
            StreamDmaSpanRecord *record = &table[index];
            int recordOffset = record->offset;
            int distance = (recordOffset + ringBytes - incoming->offset) % ringBytes;
            int consumed;

            if (distance >= incomingBytes)
                return 0;
            consumed = incoming->offset + incomingBytes - recordOffset;
            if (record->byteCount < consumed)
                consumed = record->byteCount;
            record->byteCount -= consumed;
            record->offset = (recordOffset + consumed) % ringBytes;
            if (record->byteCount == 0) {
                if (record->word0 >= 0) {
                    record->byteCount = 0;
                    record->word0 = -1;
                    record->word1 = -1;
                    record->offset = 0;
                }
                count = *(int *)(ring + DMA_RING_SPAN_COUNT) - 1;
                if (count < 0)
                    count = 0;
                *(int *)(ring + DMA_RING_SPAN_COUNT) = count;
            }
            index = (index + 1) % capacity;
            record = &table[index];
            if (record->byteCount == 0)
                return 0;
            incomingBytes = incoming->byteCount;
        }
    }
    return 0;
}

/* streamDmaRingQueueSpan  264 bytes / 66 instructions
 * contract : (ring, span) -> int success
 * confidence: high -- lock scope, full test, sentinel shortcut, complete copy, and ring updates are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two signed 64-bit words remain protocol-neutral
 *
 * ## A DOUBLE-NEGATIVE SPAN SUCCEEDS WITHOUT ENTERING THE QUEUE
 *
 * A full table fails before retirement. Otherwise retirement runs under this function's lock.
 * If `word0 < 0`, retail sets success first; when `word1 < 0` too, it immediately unlocks and
 * returns one without copying or advancing count/write index. All other accepted spans copy the
 * full 0x18 bytes into the write slot, increment count, advance modulo capacity, and return one.
 */
int streamDmaRingQueueSpan_Metropolis(
    unsigned char *ring, const StreamDmaSpanRecord *span)
{
    int success = 0;
    int count;
    int capacity;

    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    count = *(int *)(ring + DMA_RING_SPAN_COUNT);
    capacity = *(int *)(ring + DMA_RING_SPAN_CAPACITY);
    if (count < capacity) {
        StreamDmaSpanRecord *table;
        int writeIndex;

        streamDmaRingRetirePendingSpans_Metropolis(ring, span);
        if (span->word0 < 0) {
            success = 1;
            if (span->word1 < 0) {
                streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
                return success;
            }
        }
        writeIndex = *(int *)(ring + DMA_RING_SPAN_WRITE);
        table = *(StreamDmaSpanRecord **)(ring + DMA_RING_SPAN_TABLE);
        table[writeIndex] = *span;
        *(int *)(ring + DMA_RING_SPAN_COUNT) =
            *(int *)(ring + DMA_RING_SPAN_COUNT) + 1;
        *(int *)(ring + DMA_RING_SPAN_WRITE) = (writeIndex + 1) % capacity;
        success = 1;
    }
    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
    return success;
}
