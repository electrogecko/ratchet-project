/* Stream-scratch mode-two DMA pump (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int streamScratchPlatformDmaCursor_Metropolis(void);                  /* 0x194e90 */
extern void streamScratchGetDmaWriteSpan_Metropolis(
    void **outPtr0, int *outSize0, void **outPtr1, int *outSize1,
    unsigned char *scratch, int dmaCursorOffset);                            /* 0x4cca68 */
extern int streamScratchDmaCopyCircularSpan_Metropolis(
    void *kickArg,
    unsigned char *src0, int src0Size,
    unsigned char *src1, int src1Size,
    unsigned int word0, int dst0Size,
    unsigned int word1, int dst1Size);                                       /* 0x4ccb28 */

#define SCRATCH_STATE                 0x00
#define SCRATCH_BUFFER                0x34
#define SCRATCH_READ_POSITION         0x38
#define SCRATCH_OCCUPIED_BYTES        0x3C
#define SCRATCH_READ_CAPACITY         0x40
#define SCRATCH_DMA_BUFFER            0x48
#define SCRATCH_DMA_CAPACITY          0x4C
#define SCRATCH_DMA_TOTAL_WRITTEN     0x50
#define SCRATCH_DMA_WRITE_POSITION    0x58

/* streamScratchPumpMode2  388 bytes / 97 instructions
 * contract : (scratch) -> void
 * confidence: high -- state split, six-lane span call, both circular partitions, and counters are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the platform cursor is typed only by this call site; unexpected states consume stack residue
 *
 * ## RETAIL REQUIRES BOTH A FULL DMA BLOCK AND 0X400 BYTES OF ALIGNED INPUT
 *
 * State one synthesizes one span from `dmaTotalWritten`; state two obtains the live platform
 * cursor, masks it to 24 bits, and asks the span helper for up to two regions. State three returns
 * immediately. States zero and values above three fall through without initializing the four span
 * locals, faithfully exposing the retail stack-residue behavior rather than inventing safe spans.
 *
 * The input side starts at `(readPosition-occupiedBytes) mod readCapacity`. Occupied bytes are
 * truncated toward zero to a 0x400 multiple and split at the input ring end. A copy occurs only
 * when the DMA spans total at least 0x400 and the aligned input is also at least 0x400. The copy
 * result advances the lifetime total and DMA cursor while subtracting the same count from occupied.
 */
void streamScratchPumpMode2_Metropolis(unsigned char *scratch)
{
    void *span0;
    int span0Size;
    void *span1;
    int span1Size;
    int copied = 0;
    int state = *(int *)(scratch + SCRATCH_STATE);
    int occupied;
    int alignedInput;
    int aligned;
    int readCapacity;
    int inputOffset;
    int input0Size;
    int input1Size;
    int dmaPosition;

    if (state == 1) {
        int dmaCapacity = *(int *)(scratch + SCRATCH_DMA_CAPACITY);
        int totalWritten = *(int *)(scratch + SCRATCH_DMA_TOTAL_WRITTEN);

        span0 = *(unsigned char **)(scratch + SCRATCH_DMA_BUFFER) +
                totalWritten % dmaCapacity;
        span0Size = dmaCapacity - totalWritten;
        span1 = 0;
        span1Size = 0;
    } else if (state == 2) {
        int cursorOffset =
            (streamScratchPlatformDmaCursor_Metropolis() & 0x00FFFFFF) -
            *(int *)(scratch + SCRATCH_DMA_BUFFER);
        streamScratchGetDmaWriteSpan_Metropolis(
            &span0, &span0Size, &span1, &span1Size, scratch, cursorOffset);
    } else if (state == 3) {
        return;
    }

    occupied = *(int *)(scratch + SCRATCH_OCCUPIED_BYTES);
    alignedInput = occupied;
    if (alignedInput < 0)
        alignedInput += 0x3FF;
    aligned = (alignedInput >> 10) << 10;

    readCapacity = *(int *)(scratch + SCRATCH_READ_CAPACITY);
    inputOffset = (*(int *)(scratch + SCRATCH_READ_POSITION) - occupied +
                   readCapacity) % readCapacity;
    input0Size = readCapacity - inputOffset;
    if (aligned < input0Size)
        input0Size = aligned;
    input1Size = aligned - input0Size;

    if (span0Size + span1Size >= 0x400 && aligned >= 0x400) {
        copied = streamScratchDmaCopyCircularSpan_Metropolis(
            scratch,
            (unsigned char *)span0, span0Size,
            (unsigned char *)span1, span1Size,
            (unsigned int)(*(unsigned char **)(scratch + SCRATCH_BUFFER) + inputOffset),
            input0Size,
            (unsigned int)*(unsigned char **)(scratch + SCRATCH_BUFFER),
            input1Size);
    }

    dmaPosition = *(int *)(scratch + SCRATCH_DMA_WRITE_POSITION);
    *(int *)(scratch + SCRATCH_OCCUPIED_BYTES) -= copied;
    *(int *)(scratch + SCRATCH_DMA_TOTAL_WRITTEN) += copied;
    *(int *)(scratch + SCRATCH_DMA_WRITE_POSITION) =
        (dmaPosition + copied) % *(int *)(scratch + SCRATCH_DMA_CAPACITY);
}
