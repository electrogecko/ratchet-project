/* Record-backed loading-sprite GS packet builder
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct LevelSpriteRecord {
    int fallbackTextureIndex;
    unsigned short packedWidth;
    short height;
    short textureBaseField;
    short textureBase0;
    short textureBase1;
    short textureBase2;
} LevelSpriteRecord;

extern int g_levelTexturePageBase_Metropolis;                           /* 0x1fc5f0 */
extern int g_levelFallbackTexturePageBase_Metropolis;                   /* 0x1fc604 */
extern unsigned long long g_levelIndexedSpriteFallback2_Metropolis[3]; /* 0x248470 */
extern unsigned long long g_levelIndexedSpriteFallback3_Metropolis[3]; /* 0x248488 */

/* Scalar model of EE MMI `plzcw`: leading sign bits minus one. */
static int levelSpritePlzcwScalar(int value)
{
    unsigned int bits = value < 0 ? ~(unsigned int)value : (unsigned int)value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

/* levelLoadBuildSpriteGsPacket  189 instructions
 * contract : (packet,record,x,y,field10,field14,remappedIndex) -> void; builds four alternating GS packet qwords from a sprite record or one of three fallback descriptors
 * confidence: high -- seven-lane ABI, record offsets, both plzcw exponents, clamped block widths, normal/special texture paths, negative-index fallbacks, and every packed field are proven
 * matchable: NO -- retail uses MMI `plzcw` for the record width and height before selecting any remap-index branch
 * risks    : all signed fields are shifted and ORed without masking; record dimensions, texture indices, and allocation bases are trusted
 */
void levelLoadBuildSpriteGsPacket_Metropolis(
    unsigned long long *packet, const LevelSpriteRecord *record,
    int x, int y, unsigned long long field10, unsigned long long field14,
    int remappedIndex)
{
    int texturePageBase = g_levelTexturePageBase_Metropolis >> 8;
    int signedWidth = (short)record->packedWidth;
    int widthLog2 = 30 - levelSpritePlzcwScalar(signedWidth);
    int heightLog2 = 30 - levelSpritePlzcwScalar(record->height);
    int widthBlocks64 = signedWidth >> 6;
    int widthBlocks128 = signedWidth >> 7;
    int base0 = record->textureBase0 + texturePageBase;
    int base1 = record->textureBase1 + texturePageBase;
    int base2 = record->textureBase2 + texturePageBase;

    if (widthBlocks64 < 1) widthBlocks64 = 1;
    if (widthBlocks128 < 1) widthBlocks128 = 1;

    if (remappedIndex < 0) {
        if (remappedIndex < -1) {
            unsigned long long *fallback = remappedIndex == -3
                ? g_levelIndexedSpriteFallback3_Metropolis
                : g_levelIndexedSpriteFallback2_Metropolis;
            packet[0] = ((unsigned long long)(long long)y << 6) | 0x20ULL |
                ((unsigned long long)(long long)x << 32);
            packet[2] = 5;
            packet[4] = fallback[0];
            packet[6] = fallback[2];
        } else {
            packet[0] = ((unsigned long long)(long long)y << 6) | 0x20ULL |
                ((unsigned long long)(long long)x << 32);
            packet[2] = 5;
            packet[4] = 0x80000004CC007FFBULL;
            packet[6] = 0;
        }
        return;
    }

    if (record->textureBaseField == 0) {
        int fallbackBase =
            g_levelFallbackTexturePageBase_Metropolis +
            record->fallbackTextureIndex * 4;
        packet[0] = ((unsigned long long)(long long)y << 6) | 0x20ULL |
            ((unsigned long long)(long long)x << 32);
        packet[2] = field10 | (field14 << 2) |
            ((unsigned long long)(long long)remappedIndex << 24);
        packet[4] = (unsigned long long)(long long)(fallbackBase >> 8) |
            ((unsigned long long)(long long)widthBlocks64 << 14) |
            ((unsigned long long)(long long)widthLog2 << 26) |
            0x1B00000ULL |
            ((unsigned long long)(long long)heightLog2 << 30) |
            ((unsigned long long)(long long)base0 << 37) |
            0x400000000ULL | 0x8000000000000000ULL;
        packet[6] = 0x40000400004000ULL;
    } else {
        packet[0] =
            ((unsigned long long)(long long)(record->textureBaseField - 1) << 2) |
            ((unsigned long long)(long long)y << 6) | 0x20ULL |
            ((unsigned long long)(long long)x << 32);
        packet[2] = field10 | (field14 << 2) |
            ((unsigned long long)(long long)remappedIndex << 24);
        packet[4] =
            ((unsigned long long)(long long)widthBlocks64 << 14) |
            ((unsigned long long)(long long)widthLog2 << 26) |
            0x1300000ULL |
            ((unsigned long long)(long long)heightLog2 << 30) |
            ((unsigned long long)(long long)base0 << 37) |
            0x400000000ULL | 0x8000000000000000ULL;
        packet[6] =
            ((unsigned long long)(long long)widthBlocks128 << 14) |
            ((unsigned long long)(long long)base1 << 20) |
            ((unsigned long long)(long long)base2 << 40) |
            0x400000000ULL | 0x40000000000000ULL;
    }
}
