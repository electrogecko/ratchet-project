/* Loading-image packet allocation, initialization, and emit wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

extern unsigned int *g_renderGifPacketCursor_Metropolis; /* 0x249150 */
extern int g_loadingDmaMode_Metropolis;                  /* 0x245d34 */
extern unsigned int g_loadingPacketInitFlags_Metropolis; /* 0x2415f4 */
extern int g_loadingPrimaryMainBytes_Metropolis;         /* 0x2415f8 */
extern int g_loadingPrimaryOverlayBytes_Metropolis;      /* 0x2415fc */
extern int g_loadingSecondaryMainBytes_Metropolis;       /* 0x241600 */
extern int g_loadingSecondaryOverlayBytes_Metropolis;    /* 0x241604 */

extern unsigned int g_loadingPrimarySource0_Metropolis;  /* 0x241610 */
extern unsigned int g_loadingPrimarySource1_Metropolis;  /* 0x241614 */
extern void *g_loadingPrimaryFrameSource_Metropolis;     /* 0x241618 */
extern void *g_loadingPrimaryChunk0_Metropolis;          /* 0x24161c */
extern void *g_loadingPrimaryChunk1_Metropolis;          /* 0x241624 */
extern void *g_loadingPrimaryChunk2_Metropolis;          /* 0x241628 */
extern unsigned int g_loadingPrimarySource2_Metropolis;  /* 0x24162c */
extern void *g_loadingSecondaryChunk1_Metropolis;        /* 0x241630 */
extern void *g_loadingSecondaryFrameSource_Metropolis;   /* 0x241638 */
extern void *g_loadingSecondaryChunk0_Metropolis;        /* 0x24163c */
extern void *g_loadingFrameSource_Metropolis;            /* 0x1fc5d4 */

extern void *loadingImageAllocAlignedChunk_Metropolis(
    void **cursor, int size);
extern void loadingImageBuildPrimaryMainPacket_Metropolis(void);
extern void loadingImageBuildPrimaryOverlayPacket_Metropolis(void);
extern void loadingImageBuildSecondaryMainPacket_Metropolis(void);
extern void loadingImageBuildSecondaryOverlayPacket_Metropolis(void);

/* loadingImageInitPrimaryPackets_Metropolis  45 instructions
 * contract : publish three source constants, allocate three 0x40000 chunks from a
 *            selectively reset cursor, build both primary packets, and set flag bit0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed scratch addresses and allocator/builders are trusted
 *
 * ## CURSOR RESETS BEFORE CHUNK ZERO AND ONE, BUT CHUNK TWO FOLLOWS CHUNK ONE
 */
void loadingImageInitPrimaryPackets_Metropolis(void)
{
    void *cursor;

    g_loadingPrimarySource2_Metropolis = 0x00400000u;
    g_loadingPrimarySource1_Metropolis = 0x003FE000u;
    g_loadingPrimarySource0_Metropolis = 0x003FA000u;

    cursor = (void *)(uintptr_t)0x00379000u;
    g_loadingPrimaryChunk0_Metropolis =
        loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    cursor = (void *)(uintptr_t)0x00379000u;
    g_loadingPrimaryChunk1_Metropolis =
        loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    g_loadingPrimaryChunk2_Metropolis =
        loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    g_loadingPrimaryFrameSource_Metropolis = g_loadingFrameSource_Metropolis;

    loadingImageBuildPrimaryMainPacket_Metropolis();
    loadingImageBuildPrimaryOverlayPacket_Metropolis();
    g_loadingPacketInitFlags_Metropolis |= 1u;
}

/* loadingImageEmitPrimaryMainPacket_Metropolis  31 instructions
 * contract : set loading DMA mode 0x6000 and append a four-word reference pair
 *            for primary main packet 0x229590 using size +0x2415f8
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet cursor and prebuilt byte count are trusted
 *
 * ## SIZE IS ARITHMETICALLY SHIFTED BY FOUR INTO BOTH 0X3/0X5 TAG WORDS
 */
void loadingImageEmitPrimaryMainPacket_Metropolis(void)
{
    unsigned int *packet;
    int qwords = g_loadingPrimaryMainBytes_Metropolis >> 4;

    g_loadingDmaMode_Metropolis = 0x6000;
    packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = (unsigned int)qwords | 0x30000000u;
    packet[1] = 0x00229590u;
    packet[2] = 0;
    packet[3] = (unsigned int)qwords | 0x50000000u;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* loadingImageEmitPrimaryOverlayPacket_Metropolis  30 instructions
 * contract : append a four-word reference pair for overlay packet 0x22b590 using
 *            size +0x2415fc, clear loading DMA mode, and advance the cursor
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet cursor and prebuilt byte count are trusted
 *
 * ## MODE IS CLEARED AFTER WRITING BOTH TAGS BUT BEFORE CURSOR PUBLICATION
 */
void loadingImageEmitPrimaryOverlayPacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    int qwords = g_loadingPrimaryOverlayBytes_Metropolis >> 4;

    packet[0] = (unsigned int)qwords | 0x30000000u;
    packet[1] = 0x0022B590u;
    packet[2] = 0;
    packet[3] = (unsigned int)qwords | 0x50000000u;
    g_loadingDmaMode_Metropolis = 0;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* loadingImageInitSecondaryPackets_Metropolis  28 instructions
 * contract : allocate two consecutive 0x40000 chunks from 0x37c000, snapshot the
 *            shared frame source, build both secondary packets, and set flag bit1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed scratch address and allocator/builders are trusted
 *
 * ## SECONDARY CURSOR IS NEVER RESET BETWEEN ITS TWO ALLOCATIONS
 */
void loadingImageInitSecondaryPackets_Metropolis(void)
{
    void *cursor = (void *)(uintptr_t)0x0037C000u;

    g_loadingSecondaryChunk0_Metropolis =
        loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    g_loadingSecondaryChunk1_Metropolis =
        loadingImageAllocAlignedChunk_Metropolis(&cursor, 0x40000);
    g_loadingSecondaryFrameSource_Metropolis = g_loadingFrameSource_Metropolis;
    loadingImageBuildSecondaryMainPacket_Metropolis();
    loadingImageBuildSecondaryOverlayPacket_Metropolis();
    g_loadingPacketInitFlags_Metropolis |= 2u;
}

/* loadingImageEmitSecondaryPackets_Metropolis  54 instructions
 * contract : append main 0x22c190 and overlay 0x22ca30 reference pairs using their
 *            independent signed-shifted sizes, advancing after each pair
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor and both prebuilt sizes are trusted
 *
 * ## TWO COMPLETE 16-BYTE PACKETS; CURSOR IS PUBLISHED BETWEEN THEM
 */
void loadingImageEmitSecondaryPackets_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    int qwords = g_loadingSecondaryMainBytes_Metropolis >> 4;

    packet[0] = (unsigned int)qwords | 0x30000000u;
    packet[1] = 0x0022C190u;
    packet[2] = 0;
    packet[3] = (unsigned int)qwords | 0x50000000u;
    g_renderGifPacketCursor_Metropolis = packet + 4;

    packet += 4;
    qwords = g_loadingSecondaryOverlayBytes_Metropolis >> 4;
    packet[0] = (unsigned int)qwords | 0x30000000u;
    packet[1] = 0x0022CA30u;
    packet[2] = 0;
    packet[3] = (unsigned int)qwords | 0x50000000u;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}
