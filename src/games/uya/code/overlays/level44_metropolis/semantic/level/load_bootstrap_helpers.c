/* Level-load header, package, terrain, region, and preview-transfer helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelQword {
    unsigned long long lo;
    unsigned long long hi;
} LevelQword;

typedef struct LevelRegionState {
    unsigned char reserved00[0x0C];
    int regionCount;                /* +0x0c */
    unsigned char reserved10[4];
    unsigned short *remapTable;     /* +0x14 */
    unsigned char reserved18[4];
    int remapEnabled;               /* +0x1c */
    float minBounds[][4];           /* +0x20; max bounds begin at +0x40 */
} LevelRegionState;

extern unsigned char g_levelRuntimeBssBegin_Metropolis[];              /* 0x247e80 */
extern LevelQword g_levelCachedHeaderVector0_Metropolis;               /* 0x2484a0 */
extern LevelQword g_levelCachedHeaderVector1_Metropolis;               /* 0x2484b0 */
extern LevelQword g_levelCachedHeaderVector2_Metropolis;               /* 0x2484c0 */
extern LevelQword g_levelCachedHeaderVector3_Metropolis;               /* 0x2484d0 */
extern const unsigned char *g_levelCachedHeaderPayload_Metropolis;     /* 0x2484e0 */
extern unsigned char *g_levelTransitionPackage_Metropolis;             /* 0x240410 */
extern unsigned char *g_hudTextureGroupTable_Metropolis;               /* 0x248378 */
extern unsigned int g_transitionPackageSourceOffset_Metropolis;        /* 0x1f11f0 */
extern int g_transitionPackageSectorCount_Metropolis;                  /* 0x1f11f4 */
extern unsigned int g_transitionPackageArchiveBase_Metropolis;         /* 0x1f11cc */
extern unsigned char *g_levelTerrainRecordBegin_Metropolis;            /* 0x249020 */
extern int g_levelTerrainRecordCount_Metropolis;                       /* 0x249024 */
extern LevelRegionState g_levelRegionState_Metropolis;                 /* 0x264e80 */
extern int g_levelStreamFadePreviewSet_Metropolis;                     /* 0x2591b0 */
extern void *g_levelStreamFadePreviewTransferBuffer_Metropolis;        /* 0x2591ec */
extern unsigned int g_levelStreamFadePreviewArchiveBase_Metropolis;    /* 0x1f9d9c */
extern unsigned int g_levelStreamFadePreviewChunkOffsets_Metropolis[]; /* 0x1f9dd8 */

extern void memClearBlock16_Metropolis(void *dst, int bytes);
extern int assetDecompressWadPayload_Metropolis(
    const void *source, void *destination);
extern void assetRunImmediateTransferPump_Metropolis(
    void *destination, const void *source, int sectorCount);
extern int levelRegionPointInsideBounds_Metropolis(
    const void *point, const float *minBounds, const float *maxBounds);
extern void assetStartAsyncTransfer_Metropolis(
    void *destination, const void *source, int sectorCount);
extern void assetPumpTransfersUntilIdle_Metropolis(int waitForGlobalTransfer);

/* levelClearRuntimeBss  35 instructions
 * contract : () -> void; clears the fixed 0x247e80..0x3974c0 runtime span
 * confidence: high -- endpoints, 0x14f640 byte size, alignment tests, block-clear call, and byte-loop fallback are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Both fixed endpoints and their difference are 16-byte aligned, so retail's
 * generic byte-loop fallback at 0x437dc0 is unreachable for this build.
 */
void levelClearRuntimeBss_Metropolis(void)
{
    memClearBlock16_Metropolis(g_levelRuntimeBssBegin_Metropolis, 0x14F640);
}

/* levelLoadCacheHeaderVectors  22 instructions
 * contract : (header) -> void; copies four consecutive qwords to fixed caches and records header+64 as the remaining payload
 * confidence: exact -- four lq/sq pairs, cursor increments, destinations, and delay-slot payload store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelLoadCacheHeaderVectors_Metropolis(const void *header)
{
    const LevelQword *qword = (const LevelQword *)header;
    g_levelCachedHeaderVector0_Metropolis = qword[0];
    g_levelCachedHeaderVector1_Metropolis = qword[1];
    g_levelCachedHeaderVector2_Metropolis = qword[2];
    g_levelCachedHeaderVector3_Metropolis = qword[3];
    g_levelCachedHeaderPayload_Metropolis =
        (const unsigned char *)header + 0x40;
}

/* levelLoadReleaseHudTextureGroup  26 instructions
 * contract : (groupIndex,destination) -> void; aligns a nonnull destination to 16 bytes, decompresses the group's embedded payload there, then clears its runtime handle
 * confidence: high -- actual pointer contract, alignment, source-record address, base relocation, null skip, and handle offset are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : groupIndex and the transition-package record are trusted
 *
 * Ghidra named the second input `groupSize`; objdump proves the aligned value
 * remains in `$a1` as the decompressor's destination pointer.
 */
void levelLoadReleaseHudTextureGroup_Metropolis(
    int groupIndex, void *destination)
{
    void *alignedDestination =
        (void *)(((unsigned int)destination + 0xF) & ~0xFu);
    if (alignedDestination != 0) {
        unsigned int offset = *(unsigned int *)(
            g_levelTransitionPackage_Metropolis + (groupIndex + 1) * 8 + 0x18);
        assetDecompressWadPayload_Metropolis(
            g_levelTransitionPackage_Metropolis + offset,
            alignedDestination);
    }
    *(int *)(g_hudTextureGroupTable_Metropolis + groupIndex * 4 + 0x74) = 0;
}

/* levelLoadKickTransitionPackageTransfer  32 instructions
 * contract : () -> true; allocates an aligned package buffer below 0x1f37ff0, seeds header size 0x60, and synchronously transfers the archive payload after that header
 * confidence: high -- sector sizing/alignment arithmetic, allocation anchor, header store, three transfer lanes, and literal return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : archive metadata and the derived low-memory destination are trusted
 */
int levelLoadKickTransitionPackageTransfer_Metropolis(void)
{
    unsigned int reserve =
        ((unsigned int)g_transitionPackageSectorCount_Metropolis * 0x800u +
         0x1057u) & 0xFFFFF000u;
    g_levelTransitionPackage_Metropolis =
        (unsigned char *)((0x1F37FF0u - reserve) & ~0xFu);
    *(unsigned int *)g_levelTransitionPackage_Metropolis = 0x60;
    assetRunImmediateTransferPump_Metropolis(
        g_levelTransitionPackage_Metropolis + 0x60,
        (const void *)(g_transitionPackageArchiveBase_Metropolis +
                       g_transitionPackageSourceOffset_Metropolis),
        g_transitionPackageSectorCount_Metropolis);
    return 1;
}

/* levelTerrainApplyRegionRemap  35 instructions
 * contract : () -> void; fills every terrain record's region halfword with 0x7f80 when remapping is absent, otherwise replaces it through the unsigned remap table
 * confidence: high -- enable gate, count/begin globals, +0x3a field, 0x40 stride, signed source index, unsigned table load, and loop bounds are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative or oversized source indices read outside the remap table
 */
void levelTerrainApplyRegionRemap_Metropolis(void)
{
    unsigned char *record = g_levelTerrainRecordBegin_Metropolis;
    int count = g_levelTerrainRecordCount_Metropolis;
    while (count-- > 0) {
        if (g_levelRegionState_Metropolis.remapEnabled == 0) {
            *(unsigned short *)(record + 0x3A) = 0x7F80;
        } else {
            short sourceIndex = *(short *)(record + 0x3A);
            *(unsigned short *)(record + 0x3A) =
                g_levelRegionState_Metropolis.remapTable[sourceIndex];
        }
        record += 0x40;
    }
}

/* levelRegionFindContainingPoint  36 instructions
 * contract : (point) -> regionId; tests region bounds from highest index down and returns one-based id for the first match, otherwise zero
 * confidence: high -- count-minus-one start, paired 16-byte bound arrays, reverse traversal, helper lanes, one-based return, and zero fallback are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelRegionFindContainingPoint_Metropolis(const void *point)
{
    int index;
    const float *minBounds = (const float *)((const unsigned char *)
        &g_levelRegionState_Metropolis + 0x20);
    const float *maxBounds = (const float *)((const unsigned char *)
        &g_levelRegionState_Metropolis + 0x40);
    for (index = g_levelRegionState_Metropolis.regionCount - 1;
         index >= 0; --index) {
        if (levelRegionPointInsideBounds_Metropolis(
                point, minBounds + index * 4, maxBounds + index * 4))
            return index + 1;
    }
    return 0;
}

/* levelStreamFadePrefetchPreviewChunk  35 instructions
 * contract : (chunkIndex) -> true; resolves adjacent offsets in the selected 0x14c-byte preview set and synchronously drains a positive-length async transfer
 * confidence: high -- set stride, adjacent offset loads, subtraction, positive gate, destination/source/size lanes, false pump argument, and literal return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : set and chunk indices are unchecked
 */
int levelStreamFadePrefetchPreviewChunk_Metropolis(int chunkIndex)
{
    unsigned int *offsets = (unsigned int *)((unsigned char *)
        g_levelStreamFadePreviewChunkOffsets_Metropolis +
        g_levelStreamFadePreviewSet_Metropolis * 0x14C);
    unsigned int start = offsets[chunkIndex];
    int sectorCount = (int)(offsets[chunkIndex + 1] - start);
    if (sectorCount > 0) {
        assetStartAsyncTransfer_Metropolis(
            g_levelStreamFadePreviewTransferBuffer_Metropolis,
            (const void *)(g_levelStreamFadePreviewArchiveBase_Metropolis + start),
            sectorCount);
        assetPumpTransfersUntilIdle_Metropolis(0);
    }
    return 1;
}
