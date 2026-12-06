/* DMA-ring hardware resume and boundary repair (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */
extern unsigned int streamDmaRingPhysToSectorIndex_Metropolis(
    const unsigned char *ring, unsigned int physicalAddress);                /* 0x4cdb28 */
extern void streamWriteDmaChannel0Control_Metropolis(unsigned int control);  /* 0x4cdb70 */
extern void streamWriteDmaChannel1Control_Metropolis(unsigned int control);  /* 0x4cdbe0 */

#define DMA_RING_BUFFER          0x00
#define DMA_RING_TAGS            0x04
#define DMA_RING_SECTOR_COUNT    0x08
#define DMA_RING_SECTOR_CURSOR   0x0C
#define DMA_RING_PENDING_SECTORS 0x10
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

#define DMA0_MADR (*(volatile unsigned int *)0x1000B010)
#define DMA0_QWC  (*(volatile unsigned int *)0x1000B020)
#define DMA1_MADR (*(volatile unsigned int *)0x1000B410)
#define DMA1_QWC  (*(volatile unsigned int *)0x1000B420)
#define DMA1_TADR (*(volatile unsigned int *)0x1000B430)
#define IOP_DMA_COMMAND (*(volatile unsigned int *)0x10002000)
#define IOP_DMA_STATUS  (*(volatile int *)0x10002010)

/* streamDmaRingResumeIopDma  780 bytes / 195 instructions
 * contract : (ring) -> int, always one; repairs saved channel state and resumes both channels
 * confidence: high -- auxiliary rollback, both boundary repairs, pending tests, MMIO order, waits, and unlock are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : volatile C documents ordering but cannot promise byte-exact MMIO code generation
 *
 * ## SAVED AUXILIARY BITS ROLL MADR BACK BY UP TO 0X120 BYTES
 *
 * Before locking, retail sums saved bits 16..17 and 8..11, subtracts that many 0x10-byte units
 * from saved DMA1 MADR, adds the same units to QWC, and preserves AUX's low seven bits. If the
 * adjusted MADR crosses before the ring base, it wraps by the full ring size and rebuilds QWC/TADR
 * for the boundary. Crossing to another sector inside the ring similarly rebases QWC/TADR.
 *
 * Either correction checks whether the adjusted sector is already in the pending interval. If
 * not, retail moves the sector cursor to the repaired sector (or the last sector on base wrap)
 * and increments pending by one. The tag id inserted into saved CHCR is zero at the pending end
 * boundary and three otherwise.
 *
 * Saved DMA0 resumes first, but only when both its MADR and QWC are nonzero. With pending DMA1,
 * retail waits for signed status to become nonnegative, writes AUX low bits, and waits again.
 * DMA1 registers are restored in MADR/TADR/QWC order; channel one starts only for nonzero pending,
 * saved status is written afterward, running becomes one, and the lock is released.
 */
int streamDmaRingResumeIopDma_Metropolis(unsigned char *ring)
{
    unsigned int savedAux = *(unsigned int *)(ring + DMA_RING_SAVED_IOP_2020);
    unsigned int rollbackUnits =
        ((savedAux >> 16) & 3u) + ((savedAux >> 8) & 0xFu);
    unsigned int physAddr =
        *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_MADR) - rollbackUnits * 0x10u;
    unsigned int qwc =
        *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_QWC) + rollbackUnits;
    unsigned int tagAddr = *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_TADR);
    unsigned int control =
        *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_CHCR) | 0x100u;
    unsigned int base;
    int pending;

    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    base = *(unsigned int *)(ring + DMA_RING_BUFFER);

    if (physAddr < base) {
        int sectorCount = *(int *)(ring + DMA_RING_SECTOR_COUNT);
        unsigned int savedMadr =
            *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_MADR);
        unsigned int tagId = 0;
        int distance;

        qwc = (base - physAddr) >> 4;
        tagAddr = *(unsigned int *)(ring + DMA_RING_TAGS) & 0x0FFFFFFFu;
        physAddr += sectorCount * 0x800u;
        if (savedMadr != base) {
            tagId = 3;
            if (savedMadr == base + sectorCount * 0x800u)
                tagId = 0;
        }
        distance = (sectorCount -
                    *(int *)(ring + DMA_RING_SECTOR_CURSOR)) % sectorCount;
        control =
            (*(unsigned int *)(ring + DMA_RING_SAVED_DMA1_CHCR) & 0x0FFFFFFFu) |
            (tagId << 28) | 0x100u;
        pending = *(int *)(ring + DMA_RING_PENDING_SECTORS);
        if (!(distance >= 0 && distance < pending)) {
            *(int *)(ring + DMA_RING_SECTOR_CURSOR) = sectorCount - 1;
            *(int *)(ring + DMA_RING_PENDING_SECTORS) = pending + 1;
        }
    } else {
        unsigned int savedSector = streamDmaRingPhysToSectorIndex_Metropolis(
            ring, *(unsigned int *)(ring + DMA_RING_SAVED_DMA1_MADR));
        unsigned int adjustedSector =
            streamDmaRingPhysToSectorIndex_Metropolis(ring, physAddr);

        if (savedSector != adjustedSector) {
            int sectorCount = *(int *)(ring + DMA_RING_SECTOR_COUNT);
            int cursor = *(int *)(ring + DMA_RING_SECTOR_CURSOR);
            unsigned int ringBytes = (unsigned int)sectorCount << 11;
            unsigned int tagId = 3;
            int distance = ((int)adjustedSector + sectorCount - cursor) % sectorCount;
            unsigned int normalizedSaved =
                base + (*(unsigned int *)(ring + DMA_RING_SAVED_DMA1_MADR) - base) %
                       ringBytes;
            unsigned int pendingEnd;

            pending = *(int *)(ring + DMA_RING_PENDING_SECTORS);
            qwc = (base + savedSector * 0x800u - physAddr) >> 4;
            tagAddr =
                (*(unsigned int *)(ring + DMA_RING_TAGS) + savedSector * 0x10u) &
                0x0FFFFFFFu;
            pendingEnd =
                base + ((cursor + pending) % sectorCount) * 0x800u;
            if (normalizedSaved == pendingEnd)
                tagId = 0;
            control =
                (*(unsigned int *)(ring + DMA_RING_SAVED_DMA1_CHCR) & 0x0FFFFFFFu) |
                (tagId << 28) | 0x100u;

            if (!(distance >= 0 && distance < pending)) {
                *(unsigned int *)(ring + DMA_RING_SECTOR_CURSOR) = adjustedSector;
                *(int *)(ring + DMA_RING_PENDING_SECTORS) = pending + 1;
            }
        }
    }

    if (*(unsigned int *)(ring + DMA_RING_SAVED_DMA0_MADR) != 0) {
        if (*(unsigned int *)(ring + DMA_RING_SAVED_DMA0_QWC) != 0) {
            DMA0_QWC = *(unsigned int *)(ring + DMA_RING_SAVED_DMA0_QWC);
            DMA0_MADR = *(unsigned int *)(ring + DMA_RING_SAVED_DMA0_MADR);
            streamWriteDmaChannel0Control_Metropolis(
                *(unsigned int *)(ring + DMA_RING_SAVED_DMA0_CHCR) | 0x100u);
        }
    }

    pending = *(int *)(ring + DMA_RING_PENDING_SECTORS);
    if (pending != 0) {
        while (IOP_DMA_STATUS < 0) {
            /* Retail waits without yielding. */
        }
        do {
            IOP_DMA_COMMAND = savedAux & 0x7Fu;
        } while (IOP_DMA_STATUS < 0);
    }

    DMA1_MADR = physAddr;
    DMA1_TADR = tagAddr;
    DMA1_QWC = qwc;
    if (*(int *)(ring + DMA_RING_PENDING_SECTORS) != 0)
        streamWriteDmaChannel1Control_Metropolis(control);
    *(volatile unsigned int *)0x10002010 =
        *(unsigned int *)(ring + DMA_RING_SAVED_IOP_2010);
    *(int *)(ring + DMA_RING_RUNNING) = 1;
    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
    return 1;
}
