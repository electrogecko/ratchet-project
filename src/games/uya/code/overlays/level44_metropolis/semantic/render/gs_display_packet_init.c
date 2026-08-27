/* GS display-context and persistent packet initialization (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_renderGsDisplayContextStorage_Metropolis[];       /* 0x228700 */
extern unsigned char *g_renderGsDisplayContext_Metropolis;               /* 0x240588 */
extern int g_renderDisplayPacketMode_Metropolis;                          /* 0x241520 */
extern unsigned char g_renderCommitDisplayRect_Metropolis;               /* 0x24151d */
extern int g_renderFramebufferBase0_Metropolis;                           /* 0x1fc5d0 */
extern int g_renderFramebufferBase1_Metropolis;                           /* 0x1fc5d4 */
extern int g_renderFramebufferBase2_Metropolis;                           /* 0x1fc5d8 */
extern int g_renderDisplayRectX_Metropolis;                               /* 0x2405b0 */
extern int g_renderDisplayRectY_Metropolis;                               /* 0x2405b4 */
extern int g_renderDisplayRectMagH_Metropolis;                            /* 0x2405b8 */
extern int g_renderDisplayRectMagV_Metropolis;                            /* 0x2405bc */
extern int g_renderDisplayRectWidth_Metropolis;                           /* 0x2405c0 */
extern int g_renderDisplayRectHeight_Metropolis;                          /* 0x2405c4 */
extern int g_renderDisplayRectMirror_Metropolis[];                        /* 0x2405c8 */
extern unsigned long long g_renderMainDisplayPacket_Metropolis[];         /* 0x228e10 */
extern unsigned long long g_renderLoadingDisplayPacket_Metropolis[];      /* 0x228bb0 */
extern unsigned long long g_renderBlendStatePreset0_Metropolis[];         /* 0x2292f0 */
extern unsigned long long g_renderBlendStatePreset1_Metropolis[];         /* 0x229440 */
extern unsigned long long g_renderSpriteCoordinatePairs_Metropolis[];     /* 0x1a39c0 */
extern unsigned long long g_renderDisplayCoordinatePairs_Metropolis[];    /* 0x1a3b00 */
extern unsigned long long g_renderTextureStripTable100_Metropolis[];      /* 0x1a3cc0 */
extern unsigned long long g_renderTextureStripTable040_Metropolis[];      /* 0x1a3fb0 */
extern unsigned long long g_renderFramebufferStatePacket_Metropolis[];    /* 0x1a41e0 */
extern void func_0x00139638(void *context, int mode, int width, int height); /* 0x139638 */
extern void func_0x00139b38(void *packet, int format, int width, int height); /* 0x139b38 */
extern void renderCommitGsDisplayRect_Metropolis(void);                  /* 0x458130 */
extern void renderEmitGsDisplayPacket_Metropolis(int usePassedWide, int wide); /* 0x458238 */
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);    /* 0x451da0 */
extern int func_0x001264e0(int mode);                                    /* 0x1264e0 */

#define CTX_S16(offset) (*(short *)(g_renderGsDisplayContextStorage_Metropolis + (offset)))
#define CTX_U16(offset) (*(unsigned short *)(g_renderGsDisplayContextStorage_Metropolis + (offset)))
#define CTX_U32(offset) (*(unsigned int *)(g_renderGsDisplayContextStorage_Metropolis + (offset)))
#define CTX_U64(offset) (*(unsigned long long *)(g_renderGsDisplayContextStorage_Metropolis + (offset)))

static unsigned long long renderPackDisplayHeaderWord_Metropolis(void)
{
    return ((unsigned long long)(long long)CTX_S16(0x156) << 5) |
           (((CTX_U16(0x150) >> 6) & 0x3F) << 14) |
           ((unsigned long long)(long long)CTX_S16(0x154) << 20) |
           0x0000000EA8000000ULL;
}

static unsigned long long renderPackDisplayXy16_Metropolis(int x, int y)
{
    return (unsigned short)x | ((unsigned long long)(unsigned short)y << 16);
}

/* renderInitGsDisplayPackets  762 instructions
 * contract : (screenW,screenH,bufferW,bufferH,originX,originY) -> status; initializes the GS context and all persistent display/clear/strip packets
 * confidence: high -- six-lane ABI, context extraction/mirrors, both display modes, every fixed block, loop geometry, copies, and final framebuffer words are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail uses MMI `por` to zero two qwords before patching their lanes
 * risks    : all six arguments truncate to halfwords; helper output and framebuffer bases are trusted
 *
 * ## TWO ARGUMENTS LIVE BEYOND GHIDRA'S FOUR-PARAMETER SIGNATURE
 *
 * `$t0/$t1` supply originX/originY and are stored at context +0x168/+0x16a. Current callers pass
 * zero in both lanes. Screen dimensions occupy +0x150/+0x152; buffer dimensions occupy
 * +0x158/+0x15a. All are explicitly truncated to signed halfwords.
 *
 * The function builds two draw environments, extracts and mirrors display-rectangle fields, creates
 * main/loading display packets, two blend presets, two coordinate-pair tables, and two texture-strip
 * tables. Mode zero uses 0x200-wide display strips; nonzero mode uses 0x280-wide strips with a
 * different X bias. Six independent sixteen-iteration loops are retained because their coordinate
 * sources and packed high lanes differ.
 */
int renderInitGsDisplayPackets_Metropolis(
    short screenW, short screenH, short bufferW, short bufferH,
    short originX, short originY)
{
    unsigned long long *packet;
    unsigned long long displayWord;
    unsigned long long value;
    int i;

    CTX_S16(0x15C) = 1;
    CTX_S16(0x16C) = 0x31;
    CTX_S16(0x15E) = (short)(g_renderFramebufferBase0_Metropolis >> 13);
    CTX_S16(0x156) = (short)(g_renderFramebufferBase1_Metropolis >> 13);
    CTX_S16(0x16E) = (short)(g_renderFramebufferBase2_Metropolis >> 13);
    g_renderGsDisplayContext_Metropolis = g_renderGsDisplayContextStorage_Metropolis;
    CTX_U32(0x170) = 0;
    CTX_S16(0x154) = 0;
    CTX_S16(0x164) = 0;
    CTX_S16(0x150) = screenW; CTX_S16(0x152) = screenH;
    CTX_S16(0x158) = bufferW; CTX_S16(0x15A) = bufferH;
    CTX_S16(0x168) = originX; CTX_S16(0x16A) = originY;

    func_0x00139638(g_renderGsDisplayContextStorage_Metropolis, 1, bufferW, bufferH);
    CTX_U64(0x10) = (CTX_U64(0x10) & 0xFFFFFFFFFFFFFE00ULL) |
                    (CTX_U16(0x15E) & 0x1FF);
    if (g_renderDisplayPacketMode_Metropolis != 0)
        CTX_U64(0x18) = 0x001BF4FF00834140ULL;
    if (g_renderCommitDisplayRect_Metropolis == 0) {
        g_renderDisplayRectX_Metropolis = CTX_U64(0x18) & 0xFFF;
        g_renderDisplayRectY_Metropolis = (CTX_U64(0x18) >> 12) & 0x7FF;
    }
    g_renderDisplayRectMagH_Metropolis = (CTX_U64(0x18) >> 23) & 0xF;
    g_renderDisplayRectMagV_Metropolis = (CTX_U64(0x18) >> 27) & 3;
    g_renderDisplayRectWidth_Metropolis = CTX_U32(0x1C) & 0xFFF;
    g_renderDisplayRectHeight_Metropolis = (CTX_U64(0x18) >> 44) & 0x7FF;
    g_renderDisplayRectMirror_Metropolis[0] = g_renderDisplayRectX_Metropolis;
    g_renderDisplayRectMirror_Metropolis[1] = g_renderDisplayRectY_Metropolis;
    g_renderDisplayRectMirror_Metropolis[2] = g_renderDisplayRectMagH_Metropolis;
    g_renderDisplayRectMirror_Metropolis[3] = g_renderDisplayRectMagV_Metropolis;
    g_renderDisplayRectMirror_Metropolis[4] = g_renderDisplayRectWidth_Metropolis;
    g_renderDisplayRectMirror_Metropolis[5] = g_renderDisplayRectHeight_Metropolis;
    if (g_renderCommitDisplayRect_Metropolis != 0)
        renderCommitGsDisplayRect_Metropolis();

    func_0x00139b38(g_renderGsDisplayContextStorage_Metropolis + 0x40,
                    CTX_S16(0x154), CTX_S16(0x150), CTX_S16(0x152));
    CTX_U64(0x40) = (CTX_U64(0x40) & 0xFFFFFFFFFFFFFE00ULL) |
                    (CTX_U16(0x156) & 0x1FF);
    CTX_U64(0x50) = (long long)CTX_S16(0x16E) |
                    ((unsigned long long)(CTX_U16(0x16C) & 0xF) << 24);
    CTX_U64(0x30) = 0x1000000000008008ULL;
    CTX_U64(0x38) = 0xE;

    func_0x00139b38(g_renderGsDisplayContextStorage_Metropolis + 0xD0,
                    CTX_S16(0x15C), CTX_S16(0x158), CTX_S16(0x15A));
    CTX_U64(0xD0) = (CTX_U64(0xD0) & 0xFFFFFFFFFFFFFE00ULL) |
                    (CTX_U16(0x15E) & 0x1FF);
    CTX_U64(0xE0) = 0x100000000ULL;
    CTX_U64(0xC0) = 0x1000000000008008ULL;
    CTX_U64(0xC8) = 0xE;

    displayWord = renderPackDisplayHeaderWord_Metropolis();
    packet = g_renderMainDisplayPacket_Metropolis;
    packet[0] = 0x40AB400000000001ULL; packet[1] = 0xEEEE;
    packet[2] = 0x30000; packet[3] = 0x47; packet[4] = 5; packet[5] = 8;
    packet[6] = 0x100000261ULL; packet[7] = 0x14; packet[8] = displayWord;
    packet[9] = 6; packet[10] = 0x4400000000008010ULL; packet[11] = 0x5353;
    for (i = 0; i < 16; ++i) {
        unsigned long long *record = packet + 12 + i * 4;
        int x0;
        int x1;
        record[0] = (long long)(i * CTX_S16(0x150));
        if (g_renderDisplayPacketMode_Metropolis == 0) {
            x0 = i * CTX_S16(0x158) + 0x7FF8 - CTX_S16(0x158) * 8;
            x1 = (i + 1) * CTX_S16(0x158) + 0x7FF8 - CTX_S16(0x158) * 8;
        } else {
            x0 = 0x7FF8 + i * 0x280 - CTX_S16(0x158) * 8;
            x1 = 0x8278 + i * 0x280 - CTX_S16(0x158) * 8;
        }
        record[1] = renderPackDisplayXy16_Metropolis(
            x0, 0x7FF8 - CTX_S16(0x15A) * 8);
        record[2] = (long long)((i + 1) * CTX_S16(0x150)) |
                    ((unsigned long long)(long long)CTX_S16(0x152) << 20);
        record[3] = renderPackDisplayXy16_Metropolis(
            x1, 0x7FF8 + CTX_S16(0x15A) * 8);
    }
    packet[76] = 0x4400000000008001ULL; packet[77] = 0x4410;
    packet[78] = 0x181; packet[79] = 0x80000000;
    packet[80] = renderPackDisplayXy16_Metropolis(
        0x7FF8 - CTX_S16(0x158) * 8, 0x7FF8 - CTX_S16(0x15A) * 8);
    packet[81] = renderPackDisplayXy16_Metropolis(
        0x7FF8 - CTX_S16(0x158) * 8, 0x7FF8 + CTX_S16(0x15A) * 8);
    renderEmitGsDisplayPacket_Metropolis(0, 0);

    packet = g_renderLoadingDisplayPacket_Metropolis;
    packet[0] = 0x408B400000000001ULL; packet[1] = 0xEEEE;
    packet[2] = 0x31001; packet[3] = 0x47; packet[4] = 5; packet[5] = 8;
    packet[6] = 0x100000261ULL; packet[7] = 0x14; packet[8] = displayWord;
    packet[9] = 6; packet[10] = 0x4400000000008010ULL; packet[11] = 0x5353;
    for (i = 0; i < 16; ++i) {
        unsigned long long *record = packet + 12 + i * 4;
        record[0] = i << 9;
        record[1] = renderPackDisplayXy16_Metropolis(
            0x6FFC + i * 0x200, 0x7FFC - CTX_S16(0x152) * 8);
        record[2] = 0x200 + i * 0x200 |
                    ((unsigned long long)(long long)CTX_S16(0x152) << 20);
        record[3] = renderPackDisplayXy16_Metropolis(
            0x71FC + i * 0x200, 0x7FFC + CTX_S16(0x152) * 8);
    }

    packet = g_renderBlendStatePreset0_Metropolis;
    packet[0] = 0x1000000000000001ULL; packet[1] = 0xE;
    packet[2] = 0x30000; packet[3] = 0x47;
    packet[4] = 0x2400000000008001ULL; packet[5] = 0x10;
    packet[6] = 0x106; packet[7] = 0x80000000;
    packet[8] = 0x2400000000008010ULL; packet[9] = 0x44;
    for (i = 0; i < 16; ++i) {
        packet[10 + i * 2] = renderPackDisplayXy16_Metropolis(
            0x6FF8 + i * 0x200, 0x7FF8 - CTX_S16(0x152) * 8);
        packet[11 + i * 2] = renderPackDisplayXy16_Metropolis(
            0x71F8 + i * 0x200, 0x7FF8 + CTX_S16(0x152) * 8);
    }
    memCopy_Metropolis(g_renderBlendStatePreset1_Metropolis,
                        g_renderBlendStatePreset0_Metropolis, 0x150);

    for (i = 0; i < 16; ++i) {
        g_renderSpriteCoordinatePairs_Metropolis[i * 2] = renderPackDisplayXy16_Metropolis(
            0x6FF8 + i * 0x200, 0x7FF8 - CTX_S16(0x152) * 8);
        g_renderSpriteCoordinatePairs_Metropolis[i * 2 + 1] = renderPackDisplayXy16_Metropolis(
            0x71F8 + i * 0x200, 0x7FF8 + CTX_S16(0x152) * 8);
    }
    for (i = 0; i < 16; ++i) {
        int stride = g_renderDisplayPacketMode_Metropolis == 0 ? 0x200 : 0x280;
        int bias = g_renderDisplayPacketMode_Metropolis == 0 ? 0x6FF8 : 0x6BF8;
        g_renderDisplayCoordinatePairs_Metropolis[i * 2] = renderPackDisplayXy16_Metropolis(
            bias + i * stride, 0x7FF8 - CTX_S16(0x15A) * 8);
        g_renderDisplayCoordinatePairs_Metropolis[i * 2 + 1] = renderPackDisplayXy16_Metropolis(
            bias + (i + 1) * stride, 0x7FF8 + CTX_S16(0x15A) * 8);
    }
    for (i = 0; i < 16; ++i) {
        unsigned long long *record = g_renderTextureStripTable100_Metropolis + i * 4;
        record[0] = i * 0x200; record[1] = i * 0x100;
        record[2] = (i + 1) * 0x200 |
                    ((unsigned long long)(long long)CTX_S16(0x152) << 20);
        record[3] = (i + 1) * 0x100 | 0x10000000;
    }
    for (i = 0; i < 16; ++i) {
        unsigned long long *record = g_renderTextureStripTable040_Metropolis + i * 4;
        record[0] = i * 0x200; record[1] = i * 0x40;
        record[2] = (i + 1) * 0x200 |
                    ((unsigned long long)(long long)CTX_S16(0x152) << 20);
        record[3] = (i + 1) * 0x40 | 0x04000000;
    }

    value = (long long)(g_renderFramebufferBase1_Metropolis >> 8) | 0x664020000ULL;
    g_renderFramebufferStatePacket_Metropolis[10] = value;               /* 0x1a4230 */
    value = (long long)(g_renderFramebufferBase1_Metropolis >> 13) |
            0x00FFFFFF00080000ULL;
    g_renderFramebufferStatePacket_Metropolis[2] = value;                /* 0x1a41f0 */
    return func_0x001264e0(0);
}
