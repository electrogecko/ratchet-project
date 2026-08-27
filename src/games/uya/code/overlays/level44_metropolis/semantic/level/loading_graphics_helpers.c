/* Level loading frame-texture, sprite-group, GIF-state, and pulse helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelFrameTexInput {
    int base0;
    int base1;
    int width;
    int height;
} LevelFrameTexInput;

typedef struct LevelFrameTexRecord {
    unsigned long long reserved;
    short base1Blocks;
    short base0Blocks;
    signed char widthLog2;
    signed char heightLog2;
    short format;
} LevelFrameTexRecord;

typedef struct LevelFrameTexCacheRecord {
    unsigned int source0;
    unsigned short reserved4;
    unsigned short base0;
    unsigned int source1;
    unsigned char widthLog2;
    unsigned char heightLog2;
    unsigned short base1;
} LevelFrameTexCacheRecord;

extern LevelFrameTexRecord g_levelFrameTexTable_Metropolis[64];         /* 0x25a080 */
extern int g_levelFrameTexCount_Metropolis;                            /* 0x248080 */
extern LevelFrameTexCacheRecord g_frameTexCache_Metropolis[64];        /* 0x259c80 */
extern int g_frameTexCacheCount_Metropolis;                            /* 0x24807c */
extern unsigned int g_gsTextureAllocationCursor_Metropolis;            /* 0x240470 */
extern unsigned int *g_gifPacketCursor;                                /* 0x249150 */
extern unsigned char g_loadingClearState0_Metropolis[];                /* 0x2459e0 */
extern unsigned char g_loadingClearState1_Metropolis[];                /* 0x228e10 */
extern unsigned char g_loadingClearState2_Metropolis[];                /* 0x244200 */
extern int g_loadingTextPulseAlpha_Metropolis;                         /* 0x2467b8 */
extern int g_loadingTextPulseDirection_Metropolis;                     /* 0x2467bc */
extern float g_loadingTextVerticalScale_Metropolis;                    /* 0x2467c0 */
extern const char *g_loadingTextByVariant_Metropolis[4];               /* 0x2467a0 */
extern unsigned char g_loadingAssetVariant_Metropolis;                 /* 0x1a5a47 */
extern int g_renderViewportWidth_Metropolis;                           /* 0x240480 */
extern int g_renderViewportHeight_Metropolis;                          /* 0x240484 */

extern void levelLoadBuildSpriteGsPacket_Metropolis(
    void *packet, const void *spriteRecord, int x, int y,
    int field10, int field14, int remappedIndex);
extern void levelLoadBuildIndexedSpriteGsPacket_Metropolis(
    void *packet, int x, int y, int field10, int field14, int remappedIndex);
extern void fontPrintCenteredScaledAlt_Metropolis(
    float scale, int x, int y, unsigned int color,
    const char *text, int length);

/* Scalar model of EE MMI `plzcw`: leading sign bits minus one. */
static int levelPlzcwScalar(int value)
{
    unsigned int bits = value < 0 ? ~(unsigned int)value : (unsigned int)value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

/* levelLoadBuildFrameTexTable  44 instructions
 * contract : (frameTable,frameCount) -> void; converts 16-byte texture descriptors into fixed frame-texture records with block bases, plzcw exponents, and signed-width format
 * confidence: high -- input/output strides, address shifts, signed-width branch, conditional absolute values, both plzcw results, byte/halfword fields, zero qword, and live count loop are proven
 * matchable: NO -- retail uses MMI `plzcw` for both dimensions and trapping `sub` for conditional negation
 * risks    : INT_MIN negation traps when reached; a negative height is normalized only when width is negative; frameCount is not bounded to the 64-record destination
 */
void levelLoadBuildFrameTexTable_Metropolis(
    const LevelFrameTexInput *frameTable, int frameCount)
{
    LevelFrameTexRecord *out = g_levelFrameTexTable_Metropolis;
    g_levelFrameTexCount_Metropolis = 0;
    while (g_levelFrameTexCount_Metropolis < frameCount) {
        int width = frameTable->width;
        int height = frameTable->height;
        out->base0Blocks = (short)(frameTable->base0 >> 6);
        out->base1Blocks = (short)(frameTable->base1 >> 6);
        out->format = 0x13;
        if (width < 0) {
            out->format = 0x14;
            if (width <= 0) width = -width;
            if (height <= 0) height = -height;
        }
        out->widthLog2 = (signed char)(30 - levelPlzcwScalar(width));
        out->heightLog2 = (signed char)(30 - levelPlzcwScalar(height));
        out->reserved = 0;
        ++g_levelFrameTexCount_Metropolis;
        ++frameTable;
        ++out;
    }
}

/* levelLoadBuildSpritePackets  69 instructions
 * contract : (groups,spriteBase,remap,groupCount) -> void; unpacks each group, rewrites its packed count field, resolves packet remaps, and builds indexed or record-backed packets
 * confidence: high -- group/packet strides, signed high and unsigned low halves, start formula, +4 inner counter, remap gate, and corrected five/seven-lane builder ABIs are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a negative packet remap remains -1 and becomes spriteBase-0x10 on the record-backed path; all group counts/pointers are trusted
 *
 * Ghidra hid `$t0/$t1/$t2` from the record-backed builder and `$t0` from
 * the indexed builder. Those lanes carry packet fields +0x10/+0x14 and the
 * resolved remap index.
 */
void levelLoadBuildSpritePackets_Metropolis(
    void *spriteGroups, void *spriteRecordBase, const unsigned char *remapTable,
    int groupCount)
{
    unsigned char *group = (unsigned char *)spriteGroups;
    int groupIndex;
    for (groupIndex = 0; groupIndex < groupCount; ++groupIndex, group += 0x10) {
        unsigned int packed = *(unsigned int *)(group + 4);
        int packetUnits = (int)packed >> 16;
        unsigned int low = packed & 0xFFFF;
        unsigned char *packet = (unsigned char *)(unsigned int)
            (*(unsigned int *)group + (low - (unsigned int)packetUnits) * 0x10);
        int consumed;
        *(unsigned int *)(group + 4) = low;
        for (consumed = 0; consumed < packetUnits;
             consumed += 4, packet += 0x40) {
            int remappedIndex = *(int *)(packet + 0x20);
            if (remappedIndex >= 0)
                remappedIndex = remapTable[remappedIndex];
            if (spriteRecordBase != 0) {
                levelLoadBuildSpriteGsPacket_Metropolis(
                    packet,
                    (unsigned char *)spriteRecordBase + remappedIndex * 0x10,
                    *(int *)(packet + 0x00), *(int *)(packet + 0x04),
                    *(int *)(packet + 0x10), *(int *)(packet + 0x14),
                    remappedIndex);
            } else {
                levelLoadBuildIndexedSpriteGsPacket_Metropolis(
                    packet, *(int *)(packet + 0x00), *(int *)(packet + 0x04),
                    *(int *)(packet + 0x10), *(int *)(packet + 0x14),
                    remappedIndex);
            }
        }
    }
}

/* levelTextureBuildScratchFrameTex  74 instructions
 * contract : (texturePair) -> descriptor; allocates fixed/variable texture pages, optionally caches their sources and bases, and returns a packed frame-texture descriptor
 * confidence: high -- both plzcw exponents, width clamp, cursor allocations, cache cap/layout, source offsets, count increment, and every descriptor field are proven
 * matchable: NO -- retail uses MMI `plzcw` for both texture dimensions
 * risks    : dimensions and exponent-derived shifts are trusted; nonpositive values produce unusual sign-extended descriptor fields
 */
unsigned long long levelTextureBuildScratchFrameTex_Metropolis(
    const unsigned char *texturePair)
{
    int widthLog2 = 30 - levelPlzcwScalar(*(const int *)(texturePair + 8));
    int heightLog2 = 30 - levelPlzcwScalar(*(const int *)(texturePair + 12));
    int widthBlocksLog2 = widthLog2 - 6;
    unsigned int base0 = g_gsTextureAllocationCursor_Metropolis;
    unsigned int base1 = base0 + 0x400;
    unsigned int base0Blocks = base0 >> 8;
    unsigned int base1Blocks = base1 >> 8;
    unsigned long long descriptor;

    if (widthBlocksLog2 < 0) widthBlocksLog2 = 0;
    g_gsTextureAllocationCursor_Metropolis =
        base1 + (1u << ((widthLog2 + heightLog2) & 31));

    descriptor = (unsigned long long)base1Blocks |
        ((unsigned long long)(1u << (widthBlocksLog2 & 31)) << 14) |
        ((unsigned long long)(long long)widthLog2 << 26) |
        0x1300000ULL |
        ((unsigned long long)(long long)heightLog2 << 30) |
        ((unsigned long long)base0Blocks << 37) |
        0x400000000ULL | 0x8000000000000000ULL;

    if (g_frameTexCacheCount_Metropolis < 64) {
        LevelFrameTexCacheRecord *record =
            &g_frameTexCache_Metropolis[g_frameTexCacheCount_Metropolis++];
        record->source0 = (unsigned int)(texturePair + 0x20);
        record->reserved4 = 0;
        record->base0 = (unsigned short)base0Blocks;
        record->source1 = (unsigned int)(texturePair + 0x420);
        record->widthLog2 = (unsigned char)widthLog2;
        record->heightLog2 = (unsigned char)heightLog2;
        record->base1 = (unsigned short)base1Blocks;
    }
    return descriptor;
}

/* levelEmitLoadingClearGifState  64 instructions
 * contract : () -> void; emits three four-word REF/REFE-style DMA tags for the fixed loading clear-state blocks
 * confidence: exact -- all twelve tag words, three source addresses, cursor movement, and final cursor store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelEmitLoadingClearGifState_Metropolis(void)
{
    unsigned int *packet = g_gifPacketCursor;
    packet[0] = 0x30000002;
    packet[1] = (unsigned int)g_loadingClearState0_Metropolis;
    packet[2] = 0;
    packet[3] = 0x50000002;
    packet += 4;
    packet[0] = 0x30000029;
    packet[1] = (unsigned int)g_loadingClearState1_Metropolis;
    packet[2] = 0;
    packet[3] = 0x50000029;
    packet += 4;
    packet[0] = 0x30000003;
    packet[1] = (unsigned int)g_loadingClearState2_Metropolis;
    packet[2] = 0;
    packet[3] = 0x50000003;
    g_gifPacketCursor = packet + 4;
}

/* levelLoadDrawPulsingLoadingText  44 instructions
 * contract : () -> void; advances a reflected alpha pulse, derives centered position/color from the old/new values, and prints the variant loading label
 * confidence: high -- old-alpha color, direction*2 update, 32/129 reversal thresholds, store timing, vertical truncation, selector, hidden length lane, and scale 1.2 are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * The font call has one float lane plus five integer lanes; Ghidra omitted the
 * `$t0 = -1` length. Color alpha uses the old pulse value even though the new
 * value is stored before direction reversal.
 */
void levelLoadDrawPulsingLoadingText_Metropolis(void)
{
    int oldAlpha = g_loadingTextPulseAlpha_Metropolis;
    int nextAlpha = oldAlpha + g_loadingTextPulseDirection_Metropolis * 2;
    unsigned int color = ((unsigned int)oldAlpha << 24) | 0x66CCFF;
    int y;

    g_loadingTextPulseAlpha_Metropolis = nextAlpha;
    if (nextAlpha < 32)
        g_loadingTextPulseDirection_Metropolis = 1;
    else if (nextAlpha >= 129)
        g_loadingTextPulseDirection_Metropolis = -1;

    y = (int)(g_loadingTextVerticalScale_Metropolis *
              (float)g_renderViewportHeight_Metropolis);
    fontPrintCenteredScaledAlt_Metropolis(
        1.2f, g_renderViewportWidth_Metropolis >> 1, y, color,
        g_loadingTextByVariant_Metropolis[g_loadingAssetVariant_Metropolis],
        -1);
}
