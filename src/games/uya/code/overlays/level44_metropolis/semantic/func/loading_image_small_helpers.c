/* Small loading-image allocation and packet wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern short g_loadingImagePrimaryPacketCount_Metropolis;    /* 0x228850 */
extern short g_loadingImageSecondaryPacketCount_Metropolis;  /* 0x228852 */
extern int g_loadingImagePrimaryPacketLimit_Metropolis;      /* 0x241608 */
extern int g_loadingImageSecondaryPacketLimit_Metropolis;    /* 0x24160c */

extern void loadingGifEmitTextureTilePair_Metropolis(
    void *cursor, void *textureAddress, int width, int height, int transferValue);
extern void loadingImageInitPrimaryPackets_Metropolis(void);
extern void loadingImageInitSecondaryPackets_Metropolis(void);

/* loadingImageAllocAlignedChunk_Metropolis  7 instructions
 * contract : align *cursor upward to 0x2000, return it, then advance by size
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : 32-bit cursor arithmetic wraps; size is not validated
 *
 * ## CARVES A CHUNK FROM AN 8-KIB-ALIGNED LOADING ARENA
 */
void *loadingImageAllocAlignedChunk_Metropolis(unsigned int *cursor, int size)
{
    unsigned int aligned = (*cursor + 0x1FFFu) & ~0x1FFFu;
    *cursor = aligned + (unsigned int)size;
    return (void *)aligned;
}

/* loadingGifEmitTilePair256_Metropolis  9 instructions
 * contract : emit a 256x256 tile pair while forwarding the hidden transfer value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor, texture address, and transfer value are trusted
 *
 * ## SPECIALIZES THE GENERAL TILE-PAIR EMITTER TO 256 SQUARE
 */
void loadingGifEmitTilePair256_Metropolis(
    void *cursor, void *textureAddress, int transferValue)
{
    loadingGifEmitTextureTilePair_Metropolis(
        cursor, textureAddress, 256, 256, transferValue);
}

/* loadingGifEmitTilePair128_Metropolis  9 instructions
 * contract : emit a 128x128 tile pair while forwarding the hidden transfer value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor, texture address, and transfer value are trusted
 *
 * ## SPECIALIZES THE GENERAL TILE-PAIR EMITTER TO 128 SQUARE
 */
void loadingGifEmitTilePair128_Metropolis(
    void *cursor, void *textureAddress, int transferValue)
{
    loadingGifEmitTextureTilePair_Metropolis(
        cursor, textureAddress, 128, 128, transferValue);
}

/* loadingGifEmitTilePair64_Metropolis  9 instructions
 * contract : emit a 64x64 tile pair while forwarding the hidden transfer value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor, texture address, and transfer value are trusted
 *
 * ## SPECIALIZES THE GENERAL TILE-PAIR EMITTER TO 64 SQUARE
 */
void loadingGifEmitTilePair64_Metropolis(
    void *cursor, void *textureAddress, int transferValue)
{
    loadingGifEmitTextureTilePair_Metropolis(
        cursor, textureAddress, 64, 64, transferValue);
}

/* loadingImageInitAllPackets_Metropolis  15 instructions
 * contract : publish signed packet counts, then initialize both packet groups
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## SNAPSHOTS BOTH HALFWORD LIMITS BEFORE BUILDING PRIMARY THEN SECONDARY PACKETS
 */
void loadingImageInitAllPackets_Metropolis(void)
{
    g_loadingImageSecondaryPacketLimit_Metropolis =
        g_loadingImageSecondaryPacketCount_Metropolis;
    g_loadingImagePrimaryPacketLimit_Metropolis =
        g_loadingImagePrimaryPacketCount_Metropolis;
    loadingImageInitPrimaryPackets_Metropolis();
    loadingImageInitSecondaryPackets_Metropolis();
}
