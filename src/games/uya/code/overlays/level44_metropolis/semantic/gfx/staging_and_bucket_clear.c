/* Staged transfers and terrain-bucket clearing (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct GfxStagedTransfer {
    void *source;
    unsigned char *destination;
    int byteCount;
    unsigned int reserved;
} GfxStagedTransfer;

typedef struct GfxTransferDescriptor {
    unsigned char *destination;
    int reservedQwordCount;
    void *context;
    unsigned int reserved;
} GfxTransferDescriptor;

extern unsigned char *g_gfxStagingBufferBase_Metropolis;                /* 0x2403c0 */
extern int g_gfxStagingBufferCapacity_Metropolis;                       /* 0x2403c4 */
extern unsigned char *g_gfxStagingBufferCursor_Metropolis;              /* 0x2403f0 */
extern int g_gfxStagedTransferCount_Metropolis;                         /* 0x2403f4 */
extern GfxTransferDescriptor g_gfxStagedTransfers_Metropolis[64];       /* 0x2b59e0 */
extern void func_0x00126620(GfxStagedTransfer *transfer, int count);

extern unsigned char *g_gfxTerrainInstanceBucketBegin_Metropolis;       /* 0x249064 */
extern unsigned char *g_gfxTerrainInstanceBucketEnd_Metropolis;         /* 0x249068 */
extern unsigned char *g_gfxTerrainInstanceDataBasePtr_Metropolis;       /* 0x249074 */
extern unsigned char *g_gfxTerrainInstanceSourceBase_Metropolis;        /* 0x25b954 */
extern int g_gfxTerrainBuildCounts_Metropolis[3];                       /* 0x249090 */
extern unsigned char *g_gfxTerrainBuildCursor_Metropolis;               /* 0x24909c */
extern unsigned char g_gfxTerrainBuildStorage_Metropolis[];             /* 0x2b8f00 */
extern int *g_gfxPlayerCountPointer_Metropolis;                          /* 0x2412a0 */
extern unsigned char *g_gfxPlayerTerrainBucketBegins_Metropolis[4];     /* 0x2490b8 */
extern unsigned char *g_gfxPlayerTerrainBucketEnds_Metropolis[4];       /* 0x2490c8 */
extern int g_gfxPlayerTerrainBuildCounts0_Metropolis[4];                /* 0x2490e8 */
extern int g_gfxPlayerTerrainBuildCounts1_Metropolis[4];                /* 0x2490f8 */
extern int g_gfxPlayerTerrainBuildCounts2_Metropolis[4];                /* 0x249108 */

/* gfxQueueStagedQwordTransfer  61 instructions
 * contract : (source,copyQwc,reservedQwc,context) -> slot/-1/-2; copies data and reserves a destination span plus descriptor
 * confidence: high -- wrapped capacity arithmetic, signed comparison, descriptor cap/layout, helper record, cursor, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative/overflowing qword counts preserve retail wraparound and can defeat the capacity test
 */
int gfxQueueStagedQwordTransfer_Metropolis(
    void *source, int copyQwordCount, int reservedQwordCount, void *context)
{
    int reservedBytes = (int)((unsigned int)reservedQwordCount << 4);
    int available = (int)((unsigned int)g_gfxStagingBufferCapacity_Metropolis -
                          (unsigned int)(g_gfxStagingBufferCursor_Metropolis -
                                         g_gfxStagingBufferBase_Metropolis));
    GfxStagedTransfer transfer;
    int slot;

    if (available < reservedBytes) return -1;
    if (g_gfxStagedTransferCount_Metropolis == 64) return -2;

    transfer.source = source;
    transfer.destination = g_gfxStagingBufferCursor_Metropolis;
    transfer.byteCount = (int)((unsigned int)copyQwordCount << 4);
    transfer.reserved = 0;
    func_0x00126620(&transfer, 1);

    slot = g_gfxStagedTransferCount_Metropolis;
    g_gfxStagedTransfers_Metropolis[slot].destination = g_gfxStagingBufferCursor_Metropolis;
    g_gfxStagedTransfers_Metropolis[slot].reservedQwordCount = reservedQwordCount;
    g_gfxStagedTransfers_Metropolis[slot].context = context;
    g_gfxStagingBufferCursor_Metropolis += reservedBytes;
    g_gfxStagedTransferCount_Metropolis = slot + 1;
    return slot;
}

static void clearTerrainBucketRange(unsigned char *record, unsigned char *end)
{
    while (record != end) {
        *(unsigned short *)(record + 0x14) = 0xFFFF;
        *(unsigned short *)(record + 0x16) = 0;
        record[0x1F] = 0xFF;
        record += 0x20;
    }
}

/* gfxClearTerrainRenderBuckets  81 instructions
 * contract : () -> void; resets global and per-player terrain build state and clears active 0x20-byte bucket spans
 * confidence: high -- source/cursor publication, three counters, player-count gates, arrays, strides, and fields are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bucket bounds and player count are trusted; a count above four overruns all six fixed arrays
 */
void gfxClearTerrainRenderBuckets_Metropolis(void)
{
    int playerCount;
    int i;

    g_gfxTerrainInstanceDataBasePtr_Metropolis = g_gfxTerrainInstanceSourceBase_Metropolis;
    g_gfxTerrainBuildCursor_Metropolis = g_gfxTerrainBuildStorage_Metropolis;
    g_gfxTerrainBuildCounts_Metropolis[0] = 0;
    g_gfxTerrainBuildCounts_Metropolis[1] = 0;
    g_gfxTerrainBuildCounts_Metropolis[2] = 0;
    clearTerrainBucketRange(g_gfxTerrainInstanceBucketBegin_Metropolis,
                            g_gfxTerrainInstanceBucketEnd_Metropolis);

    playerCount = *g_gfxPlayerCountPointer_Metropolis;
    if (playerCount < 2) return;
    for (i = 0; i < playerCount; ++i) {
        g_gfxPlayerTerrainBuildCounts0_Metropolis[i] = 0;
        g_gfxPlayerTerrainBuildCounts1_Metropolis[i] = 0;
        g_gfxPlayerTerrainBuildCounts2_Metropolis[i] = 0;
        clearTerrainBucketRange(g_gfxPlayerTerrainBucketBegins_Metropolis[i],
                                g_gfxPlayerTerrainBucketEnds_Metropolis[i]);
    }
}
