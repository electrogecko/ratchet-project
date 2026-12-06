/* Small DMA-ring arithmetic and teardown helpers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */
extern void streamLockDestroy(int handle);                                   /* 0x126270 */
extern void streamWriteDmaChannel1Control_Metropolis(unsigned int control);   /* 0x4cdbe0 */

#define DMA_RING_BUFFER_ADDRESS 0x00
#define DMA_RING_TAG_ADDRESS    0x04
#define DMA_RING_SECTOR_COUNT   0x08
#define DMA_RING_BYTE_OFFSET    0x14
#define DMA_RING_LOCK           0x40

#define IOP_DMA1_MADR (*(volatile unsigned int *)0x1000B410)
#define IOP_DMA1_QWC  (*(volatile unsigned int *)0x1000B420)
#define IOP_DMA1_TADR (*(volatile unsigned int *)0x1000B430)

/* streamDmaRingPhysToSectorIndex  68 bytes / 17 instructions
 * contract : (ring, physicalAddress) -> sector index, with end-tag sentinel mapped to zero
 * confidence: high -- arithmetic, mask, branch, and both return delay slots are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field +0x04 is named for its address role, not for a proven allocation owner
 *
 * ## ONE MASKED TAG-END ADDRESS WRAPS TO SECTOR ZERO
 *
 * Retail first forms `(ring[+4] + ring[+8]*16 + 16) & 0x0fffffff`. An input equal to that
 * 28-bit address returns zero; every other input uses unsigned subtraction from ring `+0x00`
 * followed by a logical 11-bit shift. Out-of-range addresses therefore wrap rather than clamp.
 */
unsigned int streamDmaRingPhysToSectorIndex_Metropolis(
    const unsigned char *ring, unsigned int physicalAddress)
{
    unsigned int endTagAddress =
        (*(const unsigned int *)(ring + DMA_RING_TAG_ADDRESS)
         + *(const unsigned int *)(ring + DMA_RING_SECTOR_COUNT) * 0x10u
         + 0x10u) & 0x0FFFFFFFu;

    if (physicalAddress == endTagAddress)
        return 0;
    return (physicalAddress
        - *(const unsigned int *)(ring + DMA_RING_BUFFER_ADDRESS)) >> 11;
}

/* streamDmaRingAlignProducedToSector  84 bytes / 21 instructions
 * contract : (ring) -> void; rounds byte offset after adding 0x7ff
 * confidence: high -- lock bracketing and signed correction sequence are assembly-proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative offsets appear defensive; ordinary callers are expected to be nonnegative
 *
 * ## NEGATIVE VALUES GET AN EXTRA 0X7FF BEFORE THE ARITHMETIC SHIFT
 *
 * The usual nonnegative path computes `(offset+0x7ff)>>11<<11`. Because an arithmetic shift
 * rounds negative values down while C division truncates toward zero, retail selects
 * `offset+0xffe` when `offset+0x7ff` is negative. This preserves truncation-toward-zero behavior
 * for the signed intermediate and must not be replaced blindly with an unsigned alignment mask.
 */
void streamDmaRingAlignProducedToSector_Metropolis(unsigned char *ring)
{
    int offset;
    int roundedInput;

    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    offset = *(int *)(ring + DMA_RING_BYTE_OFFSET);
    roundedInput = offset + 0x7FF;
    if (roundedInput < 0)
        roundedInput = offset + 0xFFE;
    *(int *)(ring + DMA_RING_BYTE_OFFSET) = (roundedInput >> 11) << 11;
    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
}

/* streamDmaRingDestroy  88 bytes / 22 instructions
 * contract : (ring) -> int, always 1
 * confidence: high -- channel stop, three MMIO stores, handle destruction, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : direct volatile MMIO expresses ordering intent but is not a byte-exact compiler claim
 *
 * ## CHANNEL ONE IS STOPPED BEFORE ITS ADDRESS REGISTERS ARE CLEARED
 *
 * Retail writes control value five through the synchronized channel-one wrapper, then clears
 * QWC, MADR, and TADR in that exact order before destroying the ring's lock handle. It does not
 * free the ring buffer or descriptor storage here.
 */
int streamDmaRingDestroy_Metropolis(unsigned char *ring)
{
    streamWriteDmaChannel1Control_Metropolis(5);
    IOP_DMA1_QWC = 0;
    IOP_DMA1_MADR = 0;
    IOP_DMA1_TADR = 0;
    streamLockDestroy(*(int *)(ring + DMA_RING_LOCK));
    return 1;
}
