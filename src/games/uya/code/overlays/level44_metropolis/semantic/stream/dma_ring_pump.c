/* DMA-ring channel-one pump (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamLockAcquire(int handle);                                   /* 0x1262a0 */
extern void streamLockRelease(int handle);                                   /* 0x126280 */
extern void streamCopyAssertMessageNoop_Metropolis(const char *message);     /* 0x4cc638 */
extern void streamWriteDmaChannel1Control_Metropolis(unsigned int control);  /* 0x4cdbe0 */
extern unsigned int streamDmaRingPhysToSectorIndex_Metropolis(
    const unsigned char *ring, unsigned int physicalAddress);                /* 0x4cdb28 */
extern void streamBuildDmaTag_Metropolis(
    void *tag, unsigned int address, unsigned int id, unsigned int qwc);      /* 0x4cdc50 */
extern const char g_streamDmaPumpStoppedError_Metropolis[];                  /* 0x245920 */

#define DMA_RING_BUFFER          0x00
#define DMA_RING_TAGS            0x04
#define DMA_RING_SECTOR_COUNT    0x08
#define DMA_RING_SECTOR_CURSOR   0x0C
#define DMA_RING_PENDING_SECTORS 0x10
#define DMA_RING_BYTE_OFFSET     0x14
#define DMA_RING_LOCK            0x40
#define DMA_RING_RUNNING         0x44

#define DMA1_CHCR (*(volatile unsigned int *)0x1000B400)
#define DMA1_MADR (*(volatile unsigned int *)0x1000B410)

/* streamDmaRingPumpToIop  488 bytes / 122 instructions
 * contract : (ring) -> zero when stopped, otherwise one
 * confidence: high -- stopped lock leak, sector retirement, tag repair/build, CHCR transform, and unlock are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : direct volatile MMIO documents sample/order intent but is not a byte-exact code-generation claim
 *
 * ## THE STOPPED ERROR PATH LEAKS THE ACQUIRED LOCK
 *
 * Retail acquires the ring lock before testing `running`. Zero calls the assertion no-op and
 * returns zero without invoking the release helper. This is a genuine lock leak, not a missing
 * decompiler edge; the assembly jumps directly to register restoration.
 *
 * On the normal path channel one is stopped, CHCR and MADR are sampled, and the live sector is
 * used to retire already-consumed pending sectors. Whole sectors accumulated in byte offset are
 * truncated toward zero. If any are new, retail repairs the tag immediately preceding the new
 * run to id three, then emits the run with id three except for id zero on its last tag. Pending is
 * increased afterward. Any nonzero pending count restarts channel one; a new run also replaces
 * CHCR's high nibble with three before setting start bit 0x100.
 */
int streamDmaRingPumpToIop_Metropolis(unsigned char *ring)
{
    unsigned int savedControl;
    unsigned int currentSector;
    int sectorCount;
    int sectorDelta;
    int byteOffset;
    int alignedInput;
    int wholeSectors;
    int cursor;
    int pending;
    int tagIndex;
    int i;

    streamLockAcquire(*(int *)(ring + DMA_RING_LOCK));
    if (*(int *)(ring + DMA_RING_RUNNING) == 0) {
        streamCopyAssertMessageNoop_Metropolis(
            g_streamDmaPumpStoppedError_Metropolis);
        return 0; /* Retail deliberately omits streamLockRelease here. */
    }

    streamWriteDmaChannel1Control_Metropolis(5);
    savedControl = DMA1_CHCR;
    currentSector = streamDmaRingPhysToSectorIndex_Metropolis(ring, DMA1_MADR);
    sectorCount = *(int *)(ring + DMA_RING_SECTOR_COUNT);
    cursor = *(int *)(ring + DMA_RING_SECTOR_CURSOR);
    sectorDelta = ((int)currentSector + sectorCount - cursor) % sectorCount;

    byteOffset = *(int *)(ring + DMA_RING_BYTE_OFFSET);
    alignedInput = byteOffset;
    if (alignedInput < 0)
        alignedInput += 0x7FF;
    wholeSectors = alignedInput >> 11;
    *(int *)(ring + DMA_RING_BYTE_OFFSET) =
        byteOffset - wholeSectors * 0x800;

    pending = *(int *)(ring + DMA_RING_PENDING_SECTORS) - sectorDelta;
    cursor = (cursor + sectorDelta) % sectorCount;
    *(int *)(ring + DMA_RING_PENDING_SECTORS) = pending;
    *(int *)(ring + DMA_RING_SECTOR_CURSOR) = cursor;
    tagIndex = (cursor + pending) % sectorCount;

    if (wholeSectors > 0) {
        int previous = (cursor + pending + sectorCount - 1) % sectorCount;
        streamBuildDmaTag_Metropolis(
            *(unsigned char **)(ring + DMA_RING_TAGS) + previous * 0x10,
            (unsigned int)(*(unsigned char **)(ring + DMA_RING_BUFFER) +
                           previous * 0x800),
            3, 0x80);
    }

    for (i = 0; i < wholeSectors; ++i) {
        unsigned int id = i == wholeSectors - 1 ? 0u : 3u;
        streamBuildDmaTag_Metropolis(
            *(unsigned char **)(ring + DMA_RING_TAGS) + tagIndex * 0x10,
            (unsigned int)(*(unsigned char **)(ring + DMA_RING_BUFFER) +
                           tagIndex * 0x800),
            id, 0x80);
        tagIndex = (tagIndex + 1) % sectorCount;
    }

    pending = *(int *)(ring + DMA_RING_PENDING_SECTORS) + wholeSectors;
    *(int *)(ring + DMA_RING_PENDING_SECTORS) = pending;
    if (pending != 0) {
        if (wholeSectors > 0)
            savedControl = (savedControl & 0x0FFFFFFFu) | 0x30000000u;
        streamWriteDmaChannel1Control_Metropolis(savedControl | 0x100u);
    }

    streamLockRelease(*(int *)(ring + DMA_RING_LOCK));
    return 1;
}
