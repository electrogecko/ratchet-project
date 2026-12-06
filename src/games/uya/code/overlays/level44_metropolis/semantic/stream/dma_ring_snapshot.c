/* DMA-ring hardware-state snapshot (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */
extern void streamWriteDmaChannel0Control_Metropolis(unsigned int control);   /* 0x4cdb70 */
extern void streamWriteDmaChannel1Control_Metropolis(unsigned int control);   /* 0x4cdbe0 */

#define DMA_RING_SAVED_DMA1_MADR 0x1C
#define DMA_RING_SAVED_DMA1_TADR 0x20
#define DMA_RING_SAVED_DMA1_QWC  0x24
#define DMA_RING_SAVED_DMA1_CHCR 0x28
#define DMA_RING_SAVED_DMA0_MADR 0x2C
#define DMA_RING_SAVED_DMA0_QWC  0x30
#define DMA_RING_SAVED_DMA0_CHCR 0x34
#define DMA_RING_SAVED_IOP_2020  0x38
#define DMA_RING_SAVED_IOP_2010  0x3C
#define DMA_RING_LOCK            0x40
#define DMA_RING_RUNNING         0x44

#define DMA0_CHCR (*(volatile unsigned int *)0x1000B000)
#define DMA0_MADR (*(volatile unsigned int *)0x1000B010)
#define DMA0_QWC  (*(volatile unsigned int *)0x1000B020)
#define DMA1_CHCR (*(volatile unsigned int *)0x1000B400)
#define DMA1_MADR (*(volatile unsigned int *)0x1000B410)
#define DMA1_QWC  (*(volatile unsigned int *)0x1000B420)
#define DMA1_TADR (*(volatile unsigned int *)0x1000B430)
#define IOP_DMA_STATUS (*(volatile unsigned int *)0x10002010)
#define IOP_DMA_AUX    (*(volatile unsigned int *)0x10002020)

/* streamDmaRingSnapshotIopState  268 bytes / 67 instructions
 * contract : (ring) -> int, always one
 * confidence: high -- lock scope, stop order, every MMIO sample, wait mask, and stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : volatile C documents required ordering but does not claim byte-exact platform codegen
 *
 * ## CHANNEL ONE IS SNAPSHOTTED BEFORE WAITING; CHANNEL ZERO AFTER
 *
 * Under the ring lock, retail clears running, stops channel one with control five, and samples its
 * MADR/TADR/QWC/CHCR immediately. It then busy-waits until bits 0xF0 of 0x10002010 clear, with no
 * yield or timeout. Only afterward does it stop channel zero with control zero and sample its
 * MADR/QWC/CHCR plus 0x10002020 and a fresh 0x10002010. Reordering the samples across the wait
 * changes the saved resume state.
 */
int streamDmaRingSnapshotIopState_Metropolis(unsigned char *ring)
{
    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    *(int *)(ring + DMA_RING_RUNNING) = 0;
    streamWriteDmaChannel1Control_Metropolis(5);
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_MADR) = DMA1_MADR;
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_TADR) = DMA1_TADR;
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_QWC) = DMA1_QWC;
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_CHCR) = DMA1_CHCR;

    while ((IOP_DMA_STATUS & 0xF0u) != 0) {
        /* Retail waits without yielding. */
    }

    streamWriteDmaChannel0Control_Metropolis(0);
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA0_MADR) = DMA0_MADR;
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA0_QWC) = DMA0_QWC;
    *(unsigned int *)(ring + DMA_RING_SAVED_DMA0_CHCR) = DMA0_CHCR;
    *(unsigned int *)(ring + DMA_RING_SAVED_IOP_2020) = IOP_DMA_AUX;
    *(unsigned int *)(ring + DMA_RING_SAVED_IOP_2010) = IOP_DMA_STATUS;
    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
    return 1;
}
