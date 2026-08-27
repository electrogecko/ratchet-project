/* DMA-ring writable span calculation (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */

#define DMA_RING_BUFFER          0x00
#define DMA_RING_SECTOR_COUNT    0x08
#define DMA_RING_SECTOR_CURSOR   0x0C
#define DMA_RING_PENDING_SECTORS 0x10
#define DMA_RING_BYTE_OFFSET     0x14
#define DMA_RING_BYTE_SIZE       0x18
#define DMA_RING_LOCK            0x40

/* streamDmaRingGetWriteSpans  236 bytes / 59 instructions
 * contract : (ring, outPtr0, outSize0, outPtr1, outSize1) -> void
 * confidence: high -- hidden fifth output, lock scope, reserve arithmetic, modulo, and split are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor/pending field names capture arithmetic roles, not producer ownership
 *
 * ## TWO WHOLE SECTORS ARE ALWAYS RESERVED
 *
 * Under the ring lock, retail computes the write offset from
 * `(sectorCursor+pendingSectors)*0x800 + byteOffset`, modulo byte size. Writable bytes are
 * `(sectorCount-(pendingSectors+2))*0x800-byteOffset`; the literal two-sector reserve can make the
 * result negative and is not clamped. A tail shorter than that result produces a wrapped second
 * span. `$t0` is the live fifth output pointer omitted by Ghidra.
 */
void streamDmaRingGetWriteSpans_Metropolis(
    unsigned char *ring,
    void **outPtr0, int *outSize0, void **outPtr1, int *outSize1)
{
    unsigned char *buffer;
    int pending;
    int byteOffset;
    int byteSize;
    int writeOffset;
    int available;
    int tail;

    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    pending = *(int *)(ring + DMA_RING_PENDING_SECTORS);
    byteOffset = *(int *)(ring + DMA_RING_BYTE_OFFSET);
    byteSize = *(int *)(ring + DMA_RING_BYTE_SIZE);
    writeOffset = ((*(int *)(ring + DMA_RING_SECTOR_CURSOR) + pending) * 0x800
        + byteOffset) % byteSize;
    available = (*(int *)(ring + DMA_RING_SECTOR_COUNT) - (pending + 2)) * 0x800
        - byteOffset;
    buffer = *(unsigned char **)(ring + DMA_RING_BUFFER);
    tail = byteSize - writeOffset;

    *outPtr0 = buffer + writeOffset;
    if (tail < available) {
        *outSize0 = tail;
        *outPtr1 = buffer;
        *outSize1 = available - tail;
    } else {
        *outSize0 = available;
        *outPtr1 = 0;
        *outSize1 = 0;
    }
    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
}
