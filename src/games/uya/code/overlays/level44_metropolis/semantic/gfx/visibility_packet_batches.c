/* Hand-written visibility flag reduction and seven-qword packet batches (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct GfxBatchQword { unsigned int word[4]; } GfxBatchQword;

extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern GfxBatchQword g_gfxVisibilityPacketTemplate_Metropolis[5];       /* 0x2444d0 */
extern int g_gfxWorldVisibilityCount_Metropolis;                        /* 0x248f70 */
extern int g_gfxWorldBatchCount_Metropolis;                             /* 0x248f8c */
extern int g_gfxTerrainVisibilityCount_Metropolis;                      /* 0x249028 */
extern int g_gfxTerrainScratchVisibilityCount_Metropolis;               /* 0x249060 */
extern int g_gfxTerrainScratchBatchCount_Metropolis;                    /* 0x2490a8 */

extern int g_gfxWorldThresholds_Metropolis[];                           /* 0x2b4b60 */
extern unsigned char g_gfxWorldBucketLists_Metropolis[][16];            /* 0x2b5160 */
extern unsigned int g_gfxWorldBatchDescriptors_Metropolis[];            /* 0x2b4360 */
extern short g_gfxWorldMaterialPatches_Metropolis[][2];                 /* 0x2b4760 */
extern int g_gfxWorldVisibleIndices_Metropolis[];                       /* 0x2b4c60 */

extern int g_gfxTerrainScratchThresholds_Metropolis[];                  /* 0x2bdf00 */
extern unsigned char g_gfxTerrainScratchBucketLists_Metropolis[][16];   /* 0x2be300 */
extern unsigned int g_gfxTerrainScratchBatchDescriptors_Metropolis[];  /* 0x2bd700 */
extern short g_gfxTerrainScratchBatchOffsets_Metropolis[][2];           /* 0x2bdb00 */
extern int g_gfxTerrainScratchVisibleIndices_Metropolis[];              /* 0x2be100 */

extern unsigned int g_gfxTerrainVisibilityDescriptors_Metropolis[];    /* 0x2b5e00 */
extern short g_gfxTerrainVisibilityOffsets_Metropolis[][2];             /* 0x70002000 */

static unsigned int gfxShiftOne(unsigned int shift)
{
    return 1u << (shift & 31);
}

static void initializeVisibilityPacket(unsigned int *packet)
{
    ((GfxBatchQword *)packet)[0] = g_gfxVisibilityPacketTemplate_Metropolis[0];
    ((GfxBatchQword *)packet)[1] = g_gfxVisibilityPacketTemplate_Metropolis[1];
    ((GfxBatchQword *)packet)[2] = g_gfxVisibilityPacketTemplate_Metropolis[2];
    ((GfxBatchQword *)packet)[3] = g_gfxVisibilityPacketTemplate_Metropolis[3];
    ((GfxBatchQword *)packet)[4].word[0] = 0;
    ((GfxBatchQword *)packet)[4].word[1] = 0;
    ((GfxBatchQword *)packet)[4].word[2] = 0x53;
    ((GfxBatchQword *)packet)[4].word[3] = 0;
    ((GfxBatchQword *)packet)[5] = g_gfxVisibilityPacketTemplate_Metropolis[4];
    ((GfxBatchQword *)packet)[6].word[0] = 0;
    ((GfxBatchQword *)packet)[6].word[1] = 0;
    ((GfxBatchQword *)packet)[6].word[2] = 0;
    ((GfxBatchQword *)packet)[6].word[3] = 0;
}

static unsigned int emitVisibilityPacket(
    unsigned int offset, unsigned int level, unsigned int address, short *publishedOffset)
{
    unsigned int linear = gfxShiftOne(level);
    unsigned int square = linear << (level & 31);
    unsigned int qwc = square >> 4;
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;

    initializeVisibilityPacket(packet);
    *(short *)((unsigned char *)packet + 0x24) = (short)offset;
    if ((int)(level - 6) > 0)
        *((unsigned char *)packet + 0x26) = (unsigned char)gfxShiftOne(level - 6);
    packet[12] = linear;
    packet[13] = linear;
    packet[20] = qwc + 0x8000;
    packet[24] = qwc + 0x30000000;
    packet[25] = address;
    packet[27] = qwc + 0x50000000;
    *publishedOffset = (short)offset;
    g_renderGifPacketCursor_Metropolis = packet + 28;
    return offset + (square >> 8);
}

static unsigned int emitVisibilityPacketPairs(
    const unsigned char *flags, int count, const unsigned int *descriptors,
    short (*publishedOffsets)[2], unsigned int offset)
{
    int i;
    for (i = 0; i < count; ++i) {
        unsigned int descriptor = descriptors[i];
        unsigned int level;
        unsigned int address;
        unsigned int halfLevel;
        unsigned int halfSquare;

        publishedOffsets[i][0] = 0;
        publishedOffsets[i][1] = 0;
        if (flags[i] == 0) continue;
        level = descriptor >> 28;
        address = descriptor & 0x0FFFFFFF;
        if ((flags[i] & 2) != 0) {
            offset = emitVisibilityPacket(offset, level, address,
                                          &publishedOffsets[i][0]);
            if ((int)(offset - 0x3FFB) > 0) {
                g_renderGifPacketCursor_Metropolis -= 28;
                break;
            }
        }

        halfLevel = level - 1;
        halfSquare = gfxShiftOne(halfLevel) << (halfLevel & 31);
        offset = emitVisibilityPacket(offset, halfLevel,
                                      address + halfSquare * 4,
                                      &publishedOffsets[i][1]);
        if ((int)(offset - 0x3FFB) > 0) {
            g_renderGifPacketCursor_Metropolis -= 28;
            break;
        }
    }
    return offset;
}

static void buildBucketVisibilityFlags(
    unsigned char *flags, int flagBytes, int objectCount, const int *distances,
    const int *thresholds, const unsigned char (*bucketLists)[16], int *visibleIndices)
{
    int i;
    int *visible = visibleIndices;
    int qword;

    for (qword = 0; qword < flagBytes; ++qword) flags[qword] = 0;
    for (i = 0; i < objectCount; ++i) {
        int distance = distances[i];
        int threshold = thresholds[i];
        const unsigned char *bucket = bucketLists[i];
        unsigned char bits;

        if (distance == 0x7FFFFFFF) continue;
        *visible = i;
        if ((int)((unsigned int)threshold << 1) <= distance) continue;
        bits = threshold > distance ? 3 : 1;
        ++visible;
        while (*bucket != 0xFF) {
            flags[*bucket] |= bits;
            ++bucket;
        }
    }
    *visible = -1;
}

/* gfxDrawWorldGeometryBuckets  170 instructions
 * contract : (byteOffset) -> byteOffset; builds world visibility flags/index list and emits bounded full/half-resolution packet pairs
 * confidence: high -- scratch clearing, threshold rules, list sentinel, descriptor split, packet template/patches, cap rewind, and return scale are proven
 * matchable: NO -- retail is hand-written with trapping `add`/`addi` and MMI qword-copy idioms
 * risks    : object/bucket counts and all descriptor exponents are unchecked; threshold doubling wraps in retail arithmetic
 */
int gfxDrawWorldGeometryBuckets_Metropolis(unsigned int byteOffset)
{
    unsigned char *flags = (unsigned char *)0x70003600;
    buildBucketVisibilityFlags(flags, 0x100, g_gfxWorldVisibilityCount_Metropolis,
                               (int *)0x70003100, g_gfxWorldThresholds_Metropolis,
                               g_gfxWorldBucketLists_Metropolis,
                               g_gfxWorldVisibleIndices_Metropolis);
    return (int)(emitVisibilityPacketPairs(
        flags, g_gfxWorldBatchCount_Metropolis,
        g_gfxWorldBatchDescriptors_Metropolis,
        g_gfxWorldMaterialPatches_Metropolis, byteOffset >> 8) << 8);
}

/* gfxClearTerrainScratchFlags  172 instructions
 * contract : (byteOffset) -> byteOffset; rebuilds terrain-scratch visibility flags/index list and emits bounded packet pairs
 * confidence: high -- 0x100-byte clear, object tables, flag bits, output tables, packet layout, rewind, and return are proven
 * matchable: NO -- retail is hand-written with trapping arithmetic and MMI qword-copy idioms
 * risks    : live counts can overrun fixed scratch/tables; descriptor shifts intentionally mask to five bits
 */
int gfxClearTerrainScratchFlags_Metropolis(unsigned int byteOffset)
{
    unsigned char *flags = (unsigned char *)0x70003E00;
    buildBucketVisibilityFlags(flags, 0x100,
                               g_gfxTerrainScratchVisibilityCount_Metropolis,
                               (int *)0x70003000,
                               g_gfxTerrainScratchThresholds_Metropolis,
                               g_gfxTerrainScratchBucketLists_Metropolis,
                               g_gfxTerrainScratchVisibleIndices_Metropolis);
    return (int)(emitVisibilityPacketPairs(
        flags, g_gfxTerrainScratchBatchCount_Metropolis,
        g_gfxTerrainScratchBatchDescriptors_Metropolis,
        g_gfxTerrainScratchBatchOffsets_Metropolis, byteOffset >> 8) << 8);
}

/* gfxBuildAndSubmitTerrainVisibilityDma  144 instructions
 * contract : (byteOffset) -> byteOffset; emits terrain visibility packet pairs, submits the fixed scratch DMA, and polls completion
 * confidence: high -- 0x300-byte offset clear, flag/descriptor spans, packet cap, rewind, DMA register values, poll bit, and return are proven
 * matchable: NO -- retail uses trapping arithmetic, MMI qword copies, and a hand-scheduled busy loop
 * risks    : performs unguarded MMIO at channel 0x1000d000 and trusts the visibility count
 */
int gfxBuildAndSubmitTerrainVisibilityDma_Metropolis(unsigned int byteOffset)
{
    volatile unsigned int *dma = (volatile unsigned int *)0x1000D000;
    unsigned int offset;
    int i;

    for (i = 0; i < 0xC0; ++i)
        g_gfxTerrainVisibilityOffsets_Metropolis[i][0] =
        g_gfxTerrainVisibilityOffsets_Metropolis[i][1] = 0;
    offset = emitVisibilityPacketPairs(
        (unsigned char *)0x70003C00, g_gfxTerrainVisibilityCount_Metropolis,
        g_gfxTerrainVisibilityDescriptors_Metropolis,
        g_gfxTerrainVisibilityOffsets_Metropolis, byteOffset >> 8);
    dma[4] = 0x2B6100;
    dma[32] = 0x2000;
    dma[8] = 0x30;
    dma[0] = 0x100;
    while ((dma[0] & 0x100) != 0) {
        volatile int spin = 0x10;
        while (--spin != 0) { }
    }
    return (int)(offset << 8);
}
