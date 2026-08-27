/* Base VU1/GS-state and display packet construction (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned char g_renderProjectionState_Metropolis[];               /* 0x259980 */
extern unsigned char g_renderBaseGsPacketTemplate_Metropolis[];          /* 0x241330 */
extern unsigned char *g_renderGsDisplayContext_Metropolis;               /* 0x240588 */
extern unsigned char g_renderWideLayoutEnabled_Metropolis;               /* 0x1a5a3d */
extern int g_renderDisplayPacketMode_Metropolis;                          /* 0x241520 */
extern unsigned long long g_renderDisplayPacket_Metropolis[];            /* 0x2290a0 */
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);    /* 0x451da0 */
extern void vaVU0_addGSRegister_Metropolis(
    int reg, unsigned long long value);                                  /* 0x4c1548 */

#define PROJECTION_WORD(offset) (*(unsigned int *)(g_renderProjectionState_Metropolis + (offset)))
#define DISPLAY_SHORT(offset) (*(short *)(g_renderGsDisplayContext_Metropolis + (offset)))

/* renderEmitBaseVu1GsState  460 bytes / 115 instructions
 * contract : () -> void; emits baseline VU1 references, a copied projection packet, and two GS registers
 * confidence: high -- all three references, duplicate packed expressions, copy span, cursor publications, and GS values are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor is unconditionally dereferenced; source words are OR-packed without field masks
 *
 * ## THE TWO PROJECTION QWORDS ARE BUILT INDEPENDENTLY
 *
 * Retail reloads projection words +0x240..+0x24c and evaluates the same four-lane packing twice,
 * storing the results at template +0x10 and +0x20. It does not copy the first packed value into the
 * second slot. The complete 0x30-byte template is then copied into the live stream.
 *
 * All three leading reference packets publish the cursor separately. The final cursor publication
 * occurs in the delay slot of the first GS-register call, before register 0x51 is appended.
 */
void renderEmitBaseVu1GsState_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    unsigned long long packed;

    packet[0] = 0x30000013;
    packet[1] = 0x001A42E0;
    packet[2] = 0;
    packet[3] = 0x50000013;
    g_renderGifPacketCursor_Metropolis = packet + 4;

    packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x30000009;
    packet[1] = 0x001A4250;
    packet[2] = 0;
    packet[3] = 0x50000009;
    g_renderGifPacketCursor_Metropolis = packet + 4;

    packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x10000003;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000003;
    g_renderGifPacketCursor_Metropolis = packet + 4;

    packed = (unsigned long long)PROJECTION_WORD(0x240) |
             ((unsigned long long)PROJECTION_WORD(0x244) << 16) |
             ((unsigned long long)PROJECTION_WORD(0x248) << 32) |
             ((unsigned long long)PROJECTION_WORD(0x24C) << 48);
    *(unsigned long long *)(g_renderBaseGsPacketTemplate_Metropolis + 0x10) = packed;
    packed = (unsigned long long)PROJECTION_WORD(0x240) |
             ((unsigned long long)PROJECTION_WORD(0x244) << 16) |
             ((unsigned long long)PROJECTION_WORD(0x248) << 32) |
             ((unsigned long long)PROJECTION_WORD(0x24C) << 48);
    *(unsigned long long *)(g_renderBaseGsPacketTemplate_Metropolis + 0x20) = packed;

    packet = g_renderGifPacketCursor_Metropolis;
    memCopy_Metropolis(packet, g_renderBaseGsPacketTemplate_Metropolis, 0x30);
    g_renderGifPacketCursor_Metropolis = packet + 12;

    vaVU0_addGSRegister_Metropolis(
        0x3D,
        (unsigned long long)PROJECTION_WORD(0x250) |
        ((unsigned long long)PROJECTION_WORD(0x254) << 8) |
        ((unsigned long long)PROJECTION_WORD(0x258) << 16));
    vaVU0_addGSRegister_Metropolis(0x51, 0);
}
/* renderEmitGsDisplayPacket  468 bytes / 117 instructions
 * contract : (usePassedWide,wide) -> void; rebuilds the fixed display-header and sixteen-strip packet
 * confidence: high -- hidden selection contract, signed extent scaling, both geometry modes, constants, and loop count are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : halfword dimensions and all packed coordinates are trusted; packet storage aliases another subsystem by design
 *
 * If usePassedWide is zero, `wide` is discarded and replaced with the boolean value of the global
 * layout byte. If it is nonzero, the second argument is used exactly as passed. A false resulting
 * value scales signed context half-height +0x15a by 115/160 with signed truncation toward zero.
 *
 * Mode zero uses X bias/stride 0x6ff8/0x200; nonzero mode uses 0x6bf8/0x280. Both produce exactly
 * sixteen four-word records after the fixed ten-word header.
 */
void renderEmitGsDisplayPacket_Metropolis(int usePassedWide, int wide)
{
    unsigned long long *packet = g_renderDisplayPacket_Metropolis;
    int halfHeight;
    int y0;
    int y1;
    int xBias;
    int xStride;
    int sourceWidth;
    int i;

    packet[0] = 0x308B400000000001ULL;
    packet[1] = 0x0000000000000EEEULL;
    packet[2] = 0x0000000000030000ULL;
    packet[3] = 0x0000000000000047ULL;
    packet[4] = 0x0000000100000261ULL;
    packet[5] = 0x0000000000000014ULL;
    packet[6] = ((unsigned long long)DISPLAY_SHORT(0x156) << 5) |
                (((unsigned short)DISPLAY_SHORT(0x150) >> 6 & 0x3F) << 14) |
                ((unsigned long long)DISPLAY_SHORT(0x154) << 20) |
                0x0000000EA8000000ULL;
    packet[7] = 6;
    packet[8] = 0x4400000000008010ULL;
    packet[9] = 0x0000000000005353ULL;

    if (usePassedWide == 0) {
        wide = g_renderWideLayoutEnabled_Metropolis != 0;
    }
    halfHeight = DISPLAY_SHORT(0x15A);
    if (wide == 0) {
        halfHeight = halfHeight * 0x73 / 0xA0;
    }
    y0 = (0x7FF8 - halfHeight * 8) << 16;
    y1 = (0x7FF8 + halfHeight * 8) << 16;
    sourceWidth = DISPLAY_SHORT(0x150);
    if (g_renderDisplayPacketMode_Metropolis == 0) {
        xBias = 0x6FF8;
        xStride = 0x200;
    } else {
        xBias = 0x6BF8;
        xStride = 0x280;
    }

    for (i = 0; i < 16; ++i) {
        unsigned long long *record = packet + 10 + i * 4;
        record[0] = i * sourceWidth;
        record[1] = i * xStride + xBias | (unsigned int)y0;
        record[2] = (i + 1) * sourceWidth | 0x1A000000;
        record[3] = (i + 1) * xStride + xBias | (unsigned int)y1;
    }
}
