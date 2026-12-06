/* DMA-ring reset and tag-chain rebuild (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamDmaSpanRecord {
    long long word0;
    long long word1;
    int offset;
    int byteCount;
} StreamDmaSpanRecord;

extern void streamBuildDmaTag_Metropolis(
    void *tag, unsigned int address, unsigned int id, unsigned int qwc);        /* 0x4cdc50 */
extern void streamWriteDmaChannel1Control_Metropolis(unsigned int control);   /* 0x4cdbe0 */

#define DMA_RING_BUFFER          0x00
#define DMA_RING_TAGS            0x04
#define DMA_RING_SECTOR_COUNT    0x08
#define DMA_RING_SECTOR_CURSOR   0x0C
#define DMA_RING_PENDING_SECTORS 0x10
#define DMA_RING_BYTE_OFFSET     0x14
#define DMA_RING_RUNNING         0x44
#define DMA_RING_SPAN_TABLE      0x50
#define DMA_RING_SPAN_CAPACITY   0x54
#define DMA_RING_SPAN_COUNT      0x58
#define DMA_RING_SPAN_WRITE      0x5C

#define DMA1_MADR (*(volatile unsigned int *)0x1000B410)
#define DMA1_QWC  (*(volatile unsigned int *)0x1000B420)
#define DMA1_TADR (*(volatile unsigned int *)0x1000B430)

/* streamDmaRingReset  352 bytes / 88 instructions
 * contract : (ring) -> int, always one
 * confidence: high -- record reset, complete tag chain, terminal tag, MMIO order, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : volatile C documents MMIO order but is not a byte-exact code-generation claim
 *
 * ## RESET REBUILDS HARDWARE STATE WITHOUT ACQUIRING THE RING LOCK
 *
 * Retail sets running, clears cursor/pending/offset and span count/write index, then fills every
 * 0x18-byte span record with `{-1,-1,0,0}`. It emits one id-three/QWC-0x80 tag per 0x800-byte data
 * sector, followed by an id-two/QWC-zero terminal tag whose address points back to the masked tag
 * base.
 *
 * Finally it writes channel-one QWC zero, MADR=data base, TADR=tag base, then control five. No lock
 * helper brackets any part of reset, unlike ordinary accessors; callers must provide exclusion.
 */
int streamDmaRingReset_Metropolis(unsigned char *ring)
{
    int i;
    int sectorCount;
    StreamDmaSpanRecord *records;
    unsigned char *data;
    unsigned char *tags;

    *(int *)(ring + DMA_RING_RUNNING) = 1;
    *(int *)(ring + DMA_RING_SECTOR_CURSOR) = 0;
    *(int *)(ring + DMA_RING_PENDING_SECTORS) = 0;
    *(int *)(ring + DMA_RING_BYTE_OFFSET) = 0;
    *(int *)(ring + DMA_RING_SPAN_COUNT) = 0;
    *(int *)(ring + DMA_RING_SPAN_WRITE) = 0;

    records = *(StreamDmaSpanRecord **)(ring + DMA_RING_SPAN_TABLE);
    for (i = 0; i < *(int *)(ring + DMA_RING_SPAN_CAPACITY); ++i) {
        records[i].word0 = -1;
        records[i].word1 = -1;
        records[i].offset = 0;
        records[i].byteCount = 0;
    }

    data = *(unsigned char **)(ring + DMA_RING_BUFFER);
    tags = *(unsigned char **)(ring + DMA_RING_TAGS);
    sectorCount = *(int *)(ring + DMA_RING_SECTOR_COUNT);
    for (i = 0; i < sectorCount; ++i) {
        streamBuildDmaTag_Metropolis(
            tags + i * 0x10,
            ((unsigned int)data + i * 0x800u) & 0x0FFFFFFFu,
            3, 0x80);
    }
    streamBuildDmaTag_Metropolis(
        tags + i * 0x10,
        (unsigned int)tags & 0x0FFFFFFFu,
        2, 0);

    DMA1_QWC = 0;
    DMA1_MADR = (unsigned int)data & 0x0FFFFFFFu;
    DMA1_TADR = (unsigned int)tags & 0x0FFFFFFFu;
    streamWriteDmaChannel1Control_Metropolis(5);
    return 1;
}
