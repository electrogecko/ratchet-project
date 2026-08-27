/* Stream-scratch readable and DMA span bookkeeping (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

#define SCRATCH_STATE             0x00
#define SCRATCH_MODE              0x04
#define SCRATCH_PREFIX_CONSUMED   0x30
#define SCRATCH_BUFFER            0x34
#define SCRATCH_READ_POSITION     0x38
#define SCRATCH_OCCUPIED_BYTES    0x3C
#define SCRATCH_READ_CAPACITY     0x40
#define SCRATCH_TOTAL_CONSUMED    0x44
#define SCRATCH_DMA_BUFFER        0x48
#define SCRATCH_DMA_CAPACITY      0x4C
#define SCRATCH_DMA_WRITE_POSITION 0x58

/* streamScratchGetReadableSpan  208 bytes / 52 instructions
 * contract : (scratch, outPtr0, outSize0, outPtr1, outSize1) -> void
 * confidence: high -- hidden fifth output, all three shapes, and return delay-slot stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state and count field names describe this consumer rather than a complete scratch ABI
 *
 * ## STATE ZERO CAN EXPOSE TWO UNRELATED STORAGE REGIONS
 *
 * Before the 0x28-byte prefix is consumed, non-mode-four scratch exposes the remaining inline
 * bytes at `scratch+8+prefixConsumed` as span zero and the entire external buffer as span one.
 * Mode four exposes only the external buffer. Later states expose `capacity-occupiedBytes` from
 * the circular buffer, split at the end when necessary. `$t0` is a live fifth output pointer that
 * Ghidra omitted; every path writes it.
 */
void streamScratchGetReadableSpan_Metropolis(
    unsigned char *scratch,
    void **outPtr0, int *outSize0, void **outPtr1, int *outSize1)
{
    unsigned char *buffer;
    int capacity;
    int readPosition;
    int available;
    int tail;

    if (*(int *)(scratch + SCRATCH_STATE) == 0) {
        if (*(int *)(scratch + SCRATCH_MODE) != 4) {
            int consumed = *(int *)(scratch + SCRATCH_PREFIX_CONSUMED);
            *outPtr0 = scratch + 8 + consumed;
            *outSize0 = 0x28 - consumed;
            *outPtr1 = *(void **)(scratch + SCRATCH_BUFFER);
            *outSize1 = *(int *)(scratch + SCRATCH_READ_CAPACITY);
            return;
        }
        *outPtr0 = *(void **)(scratch + SCRATCH_BUFFER);
        *outSize0 = *(int *)(scratch + SCRATCH_READ_CAPACITY);
        *outPtr1 = 0;
        *outSize1 = 0;
        return;
    }

    buffer = *(unsigned char **)(scratch + SCRATCH_BUFFER);
    capacity = *(int *)(scratch + SCRATCH_READ_CAPACITY);
    readPosition = *(int *)(scratch + SCRATCH_READ_POSITION);
    available = capacity - *(int *)(scratch + SCRATCH_OCCUPIED_BYTES);
    tail = capacity - readPosition;
    *outPtr0 = buffer + readPosition;
    if (tail < available) {
        *outSize0 = tail;
        *outPtr1 = buffer;
        *outSize1 = available - tail;
    } else {
        *outSize0 = available;
        *outPtr1 = 0;
        *outSize1 = 0;
    }
}

/* streamScratchConsumeReadableSpan  192 bytes / 48 instructions
 * contract : (scratch, bytes) -> void
 * confidence: high -- prefix clamp, state transition, mode-three alignment, counters, and modulo are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative byte counts are not rejected and retain MIPS signed-remainder behavior
 *
 * ## MODE FOUR SKIPS THE PREFIX WITHOUT CONSUMING ANY BYTES
 *
 * In state zero, mode four sets state one and leaves `bytes` untouched. Other modes consume at
 * most the remaining 0x28-byte inline prefix, transition at offset 0x28, and carry only the
 * remainder into circular bookkeeping. Mode three first truncates capacity toward zero to a
 * 0x100 multiple. Retail then advances occupied, lifetime-total, and read-position fields without
 * clamping the caller's byte count.
 */
void streamScratchConsumeReadableSpan_Metropolis(
    unsigned char *scratch, int bytes)
{
    int capacity;
    int readPosition;

    if (*(int *)(scratch + SCRATCH_STATE) == 0) {
        if (*(int *)(scratch + SCRATCH_MODE) == 4) {
            *(int *)(scratch + SCRATCH_STATE) = 1;
        } else {
            int consumed = *(int *)(scratch + SCRATCH_PREFIX_CONSUMED);
            int prefixBytes = 0x28 - consumed;
            int take = bytes <= prefixBytes ? bytes : prefixBytes;
            consumed += take;
            *(int *)(scratch + SCRATCH_PREFIX_CONSUMED) = consumed;
            if (consumed >= 0x28)
                *(int *)(scratch + SCRATCH_STATE) = 1;
            bytes -= take;
        }
    }

    capacity = *(int *)(scratch + SCRATCH_READ_CAPACITY);
    if (*(int *)(scratch + SCRATCH_MODE) == 3) {
        int alignedInput = capacity;
        if (alignedInput < 0)
            alignedInput += 0xFF;
        capacity = (alignedInput >> 8) << 8;
        *(int *)(scratch + SCRATCH_READ_CAPACITY) = capacity;
    }
    readPosition = *(int *)(scratch + SCRATCH_READ_POSITION);
    *(int *)(scratch + SCRATCH_OCCUPIED_BYTES) += bytes;
    *(int *)(scratch + SCRATCH_TOTAL_CONSUMED) += bytes;
    *(int *)(scratch + SCRATCH_READ_POSITION) = (readPosition + bytes) % capacity;
}

/* streamScratchGetDmaWriteSpan  192 bytes / 48 instructions
 * contract : (outPtr0, outSize0, outPtr1, outSize1, scratch, dmaCursorOffset) -> void
 * confidence: high -- six argument lanes, unsigned safety window, signed remainder, and split are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : dmaCursorOffset is caller-derived from a masked platform address
 *
 * ## A 0X400 SAFETY WINDOW CAN RETURN THE BUFFER POINTER WITH ZERO LENGTH
 *
 * If unsigned `dmaCursorOffset-writePosition` is below 0x400, both output pointers equal the DMA
 * buffer and both sizes are zero. Otherwise retail computes a signed circular remainder after
 * subtracting 0x400, truncates it toward zero to a 0x400 multiple, and returns one or two spans.
 */
void streamScratchGetDmaWriteSpan_Metropolis(
    void **outPtr0, int *outSize0, void **outPtr1, int *outSize1,
    unsigned char *scratch, int dmaCursorOffset)
{
    unsigned char *buffer = *(unsigned char **)(scratch + SCRATCH_DMA_BUFFER);
    int capacity = *(int *)(scratch + SCRATCH_DMA_CAPACITY);
    int writePosition = *(int *)(scratch + SCRATCH_DMA_WRITE_POSITION);
    int available = ((dmaCursorOffset + capacity - writePosition) - 0x400) % capacity;
    int alignedInput;
    int aligned;
    int tail;

    if ((unsigned int)(dmaCursorOffset - writePosition) < 0x400u) {
        *outPtr0 = buffer;
        *outSize0 = 0;
        *outPtr1 = buffer;
        *outSize1 = 0;
        return;
    }

    alignedInput = available;
    if (alignedInput < 0)
        alignedInput += 0x3FF;
    aligned = (alignedInput >> 10) << 10;
    tail = capacity - writePosition;
    *outPtr0 = buffer + writePosition;
    if (aligned <= tail) {
        *outSize0 = aligned;
        *outPtr1 = 0;
        *outSize1 = 0;
    } else {
        *outSize0 = tail;
        *outPtr1 = buffer;
        *outSize1 = aligned - tail;
    }
}
