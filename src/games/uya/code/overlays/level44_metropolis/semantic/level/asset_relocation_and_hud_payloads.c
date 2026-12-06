/* Texture/view relocation and HUD payload installation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelTextureDictionary {
    int pointerCount;
    int reserved04;
    int imageOffset;
    int imageBytes;
    int pointers[];
} LevelTextureDictionary;

typedef struct LevelUvRectInput {
    int page0;
    int coordinate0;
    int page1;
    int dimension;
} LevelUvRectInput;

typedef struct LevelViewGeometry {
    unsigned int reserved00;
    short initialized;
    short groupCount;
    unsigned int reserved08;
    short frameCount;
    short reserved0E;
    unsigned char *frameTable;
    unsigned char *payload14;
    unsigned char *payload18;
    unsigned char *payload1C;
    unsigned char *groups[];
} LevelViewGeometry;

extern unsigned char g_levelTextureDictionaryImage_Metropolis[];       /* 0x293230 */
extern unsigned char *g_levelTextureDictionaryPointers_Metropolis[];   /* 0x292fd8 */
extern unsigned int g_levelUvRectPackedTable_Metropolis[][2];          /* 0x292980 */
extern int g_levelUvRectCount_Metropolis;                              /* 0x24881c */
extern LevelViewGeometry *g_levelViewGeometry_Metropolis;              /* 0x248fa0 */
extern unsigned char *g_levelTransitionPackage_Metropolis;             /* 0x240410 */
extern unsigned int g_hudTexturePayloadRoundedSizes_Metropolis[5];     /* 0x2483a0 */
extern unsigned char *g_hudTextureGroupTable_Metropolis;               /* 0x248378 */
extern unsigned char *g_hudTextureTable1_Metropolis;                   /* 0x24837c */
extern unsigned char *g_hudTextureTable2_Metropolis;                   /* 0x248380 */
extern unsigned char *g_hudTextureTable3_Metropolis;                   /* 0x248384 */
extern unsigned char *g_hudTextureTable4_Metropolis;                   /* 0x248388 */
extern unsigned int g_levelMemoryLayout_Metropolis[40];                /* 0x25b940 */
extern const char g_hudAllocationDebugSource_Metropolis[];             /* 0x242ea0 */
extern const char g_hudBank0TransferContext_Metropolis[];              /* 0x242eb0 */

extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);
extern void *hudScratchAllocAligned_Metropolis(
    int bytes, int flags, const char *debugSource, int debugLine);
extern void levelLoadReleaseHudTextureGroup_Metropolis(
    int groupIndex, unsigned char *destination);
extern int gfxQueueStagedQwordTransfer_Metropolis(
    void *source, int copyQwordCount, int reservedQwordCount, void *context);
extern void hudTextureUploadGroupEntries_Metropolis(
    int groupIndex, unsigned char *base, int install);
extern void func_0x001264e0(int value);
extern void hudTextureApplyGroupBase_Metropolis(
    int groupIndex, unsigned char *base);
extern void metropolisRecoveredDirectCall_0045d030(void);

/* Scalar model of EE MMI `plzcw`: leading sign bits minus one. */
static int levelRelocationPlzcwScalar(int value)
{
    unsigned int bits = value < 0 ? ~(unsigned int)value : (unsigned int)value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

/* levelLoadRelocateTextureDictionary  71 instructions
 * contract : (dictionary,imageBase,uvRects,uvRectCount) -> void; relocates dictionary pointers, copies its image, and packs UV/page descriptors into fixed globals
 * confidence: high -- pointer correction/base substitution, copy range, 16-byte input stride, both packed formulas, count publication, and loop gates are proven
 * matchable: NO -- retail uses MMI `plzcw` for each UV rectangle dimension
 * risks    : pointer and UV counts are unbounded; signed offsets and packed fields are not masked; plzcw accepts zero/negative dimensions
 */
void levelLoadRelocateTextureDictionary_Metropolis(
    const LevelTextureDictionary *dictionary, int imageBase,
    const LevelUvRectInput *uvRects, int uvRectCount)
{
    int i;
    int correction = dictionary->imageOffset -
        (int)(unsigned int)g_levelTextureDictionaryImage_Metropolis;

    for (i = 0; i < dictionary->pointerCount; ++i) {
        int offset = dictionary->pointers[i];
        g_levelTextureDictionaryPointers_Metropolis[i] = offset == 0
            ? g_levelTextureDictionaryImage_Metropolis
            : (unsigned char *)(unsigned int)(offset - correction);
    }
    memCopy_Metropolis(
        g_levelTextureDictionaryImage_Metropolis,
        (const unsigned char *)dictionary + dictionary->imageOffset,
        dictionary->imageBytes);

    g_levelUvRectCount_Metropolis = 0;
    while (g_levelUvRectCount_Metropolis < uvRectCount) {
        int out = g_levelUvRectCount_Metropolis;
        g_levelUvRectPackedTable_Metropolis[out][0] =
            (imageBase + uvRects->page0) * 16 + uvRects->coordinate0;
        g_levelUvRectPackedTable_Metropolis[out][1] =
            (imageBase + uvRects->page1) * 16 +
            (30 - levelRelocationPlzcwScalar(uvRects->dimension));
        g_levelUvRectCount_Metropolis = out + 1;
        ++uvRects;
    }
}

/* levelLoadRelocateViewGeometry  104 instructions
 * contract : (viewGeometry) -> void; publishes and base-relocates view geometry, converts frame descriptors, normalizes group headers, and relocates nested packet pointers
 * confidence: high -- header fields, signed counts, 16/32-byte strides, frame conversions, flag fallback, and nested +0x20 pointer relocation are proven
 * matchable: NO -- retail uses MMI `plzcw` for both dimensions of every frame descriptor
 * risks    : all counts, offsets, and nested pointers are trusted; repeated invocation relocates already-relocated fields again
 */
void levelLoadRelocateViewGeometry_Metropolis(LevelViewGeometry *view)
{
    int i;

    g_levelViewGeometry_Metropolis = view;
    view->initialized = 1;
    view->frameTable += (unsigned int)view;
    view->payload14 += (unsigned int)view;
    view->payload18 += (unsigned int)view;
    if (view->payload1C != 0)
        view->payload1C += (unsigned int)view;

    for (i = 0; i < view->frameCount; ++i) {
        int *source = (int *)(view->frameTable + i * 0x10);
        unsigned char *out = view->frameTable + i * 0x10;
        int base0 = source[0];
        int base1 = source[1];
        int width = source[2];
        int height = source[3];
        *(unsigned long long *)out = 0;
        *(short *)(out + 8) = (short)(base1 >> 4);
        *(short *)(out + 10) = (short)(base0 >> 4);
        *(short *)(out + 12) =
            (short)(30 - levelRelocationPlzcwScalar(width));
        *(short *)(out + 14) =
            (short)(30 - levelRelocationPlzcwScalar(height));
    }

    for (i = 0; i < view->groupCount; ++i) {
        unsigned char *group = view->groups[i] + (unsigned int)view;
        int packet;
        if ((*(unsigned short *)(group + 2) & 1) == 0 &&
            *(short *)(group + 4) != 0) {
            *(unsigned short *)(group + 2) = *(unsigned short *)(group + 4);
            *(short *)(group + 4) = 0;
        }
        view->groups[i] = group;
        for (packet = 0; packet < *(short *)group; ++packet) {
            unsigned char **nested =
                (unsigned char **)(group + packet * 0x20 + 0x20);
            *nested += (unsigned int)view;
        }
    }
}

/* levelLoadCopyHudTexturePayloads  117 instructions
 * contract : () -> void; snapshots rounded group sizes, copies/relocates the core HUD table, stages group zero, installs group one, and runs final HUD setup
 * confidence: high -- five-size stride, alignments, hidden allocator/debug lanes, table offsets, conditional group flows, staged-transfer ABI, and call order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocation/copy/queue failures are unchecked; group-zero upload receives a failed negative queue slot in the table unchanged
 */
void levelLoadCopyHudTexturePayloads_Metropolis(void)
{
    unsigned char *package = g_levelTransitionPackage_Metropolis;
    unsigned char *table;
    unsigned int bytes;
    int i;

    for (i = 0; i < 5; ++i)
        g_hudTexturePayloadRoundedSizes_Metropolis[i] =
            (*(unsigned int *)(package + 0x24 + i * 8) + 63) & ~63u;

    bytes = (*(unsigned int *)(package + 0x1C) + 63) & ~63u;
    table = hudScratchAllocAligned_Metropolis(
        (int)bytes, 0, g_hudAllocationDebugSource_Metropolis, 926);
    memCopyBlock16_Metropolis(
        table, package + *(unsigned int *)(package + 0x18), (int)bytes);
    g_hudTextureGroupTable_Metropolis = table;
    g_hudTextureTable1_Metropolis = table + *(unsigned int *)(table + 4);
    g_hudTextureTable2_Metropolis = table + *(unsigned int *)(table + 8);
    g_hudTextureTable4_Metropolis = table + *(unsigned int *)(table + 0x0C);
    g_hudTextureTable3_Metropolis = table + *(unsigned int *)(table + 0x10);

    if (*(int *)(table + 0x54) != 0) {
        unsigned char *base =
            (unsigned char *)(unsigned int)g_levelMemoryLayout_Metropolis[4] +
            0x30000;
        int qwords = (int)(g_hudTexturePayloadRoundedSizes_Metropolis[0] >> 4);
        int slot;
        levelLoadReleaseHudTextureGroup_Metropolis(0, base);
        slot = gfxQueueStagedQwordTransfer_Metropolis(
            package + *(unsigned int *)(package + 0x20), qwords, qwords,
            (void *)g_hudBank0TransferContext_Metropolis);
        *(int *)(table + 0x94) = slot;
        hudTextureUploadGroupEntries_Metropolis(0, base, 1);
    }
    if (*(int *)(table + 0x58) != 0) {
        unsigned char *base = hudScratchAllocAligned_Metropolis(
            *(int *)(table + 0x58), 0, g_hudAllocationDebugSource_Metropolis,
            974);
        levelLoadReleaseHudTextureGroup_Metropolis(1, base);
        func_0x001264e0(0);
        hudTextureApplyGroupBase_Metropolis(1, base);
    }
    metropolisRecoveredDirectCall_0045d030();
}
