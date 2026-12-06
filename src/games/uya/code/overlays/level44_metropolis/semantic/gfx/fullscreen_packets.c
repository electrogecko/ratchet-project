/* Full-screen overlay mask/restore GIF packets (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern short g_gfxDisplayWidth_Metropolis;                              /* 0x228850 */
extern short g_gfxDisplayHeight_Metropolis;                             /* 0x228852 */
extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern void vaVU0_addGSRegister_Metropolis(unsigned int reg, unsigned int value);

static unsigned long long packOverlayXy(int x, int y)
{
    return (unsigned long long)(long long)x |
           ((unsigned long long)(long long)y << 16);
}

static unsigned int *emitFullscreenStripHeader(unsigned long long rgba, int restore)
{
    int groups = g_gfxDisplayWidth_Metropolis / 32;
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    unsigned int *body;
    int i;
    int x0;
    int x1;
    int y0 = g_gfxDisplayHeight_Metropolis * -8 + 0x8000;
    int y1 = g_gfxDisplayHeight_Metropolis * 8 + 0x7FF0;

    packet[0] = (unsigned int)(groups + 5) | 0x10000000;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = (unsigned int)(groups + 5) | 0x50000000;
    body = packet;
    g_renderGifPacketCursor_Metropolis = packet + 4;

    body[4] = 1;          body[5] = 0x10000000;
    body[6] = 0x0E;       body[7] = 0;
    body[8] = restore ? 0x35801 : 0x35001; body[9] = 0;
    body[10] = 0x47;      body[11] = 0;
    body[12] = restore ? 1 : 0x8001; body[13] = 0x24000000;
    body[14] = 0x10;      body[15] = 0;
    body[16] = 0x146;     body[17] = 0;
    *(unsigned long long *)(body + 18) = rgba;
    *(unsigned long long *)(body + 20) =
        (unsigned int)groups | 0x2400000000008000ULL;
    body[22] = 0x44;      body[23] = 0;

    x0 = g_gfxDisplayWidth_Metropolis * -8 + 0x8000;
    x1 = g_gfxDisplayWidth_Metropolis * -8 + 0x8200;
    for (i = 0; i < groups; ++i) {
        unsigned long long *vertices = (unsigned long long *)(body + 24 + i * 4);
        vertices[0] = packOverlayXy(x0, y0);
        vertices[1] = packOverlayXy(x1, y1);
        x0 += 0x200;
        x1 += 0x200;
    }

    g_renderGifPacketCursor_Metropolis += groups * 4 + 0x14;
    return g_renderGifPacketCursor_Metropolis;
}

/* gfxEmitOverlayFullscreenMask  108 instructions
 * contract : () -> void; emits a fixed-color full-height strip in 32-pixel groups after setting GS register 0x42
 * confidence: high -- signed width division, call arguments, all packet constants, coordinate stepping, and cursor math are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative dimensions preserve signed coordinate/group behavior; cursor capacity is unchecked
 */
void gfxEmitOverlayFullscreenMask_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x42, 100);
    (void)emitFullscreenStripHeader(0x0000000080808080ULL, 0);
}

/* gfxEmitOverlayFullscreenRestore  115 instructions
 * contract : (rgba) -> void; emits the restore strip, then appends a one-qword terminal packet
 * confidence: high -- rgba lane, restore constants, coordinate loop, terminal words, and both cursor advances are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative dimensions preserve signed behavior; cursor capacity is unchecked
 */
void gfxEmitOverlayFullscreenRestore_Metropolis(unsigned long long rgba)
{
    unsigned int *packet = emitFullscreenStripHeader(rgba, 1);
    packet[0] = 0x10000000;
    packet[1] = 0;
    packet[2] = 0x13000000;
    packet[3] = 0;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}
