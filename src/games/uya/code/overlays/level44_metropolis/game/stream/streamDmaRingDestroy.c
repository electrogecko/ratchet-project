/* shelf-compile-profile: opt_stack */
/* Subsystem: stream | Shelf: streamDmaRingDestroy */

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

