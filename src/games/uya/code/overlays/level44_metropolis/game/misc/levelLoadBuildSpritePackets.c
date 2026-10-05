/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: levelLoadBuildSpritePackets */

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