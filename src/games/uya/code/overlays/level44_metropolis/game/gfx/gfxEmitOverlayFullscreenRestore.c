// shelf-compile-profile: g8_opt_stack_stripsetup_ps2eeas_g0

typedef unsigned long PacketWord;
extern unsigned int *D_00249150;
extern short D_00228700[];

void gfxEmitOverlayFullscreenRestore_Metropolis(PacketWord color)
{
    int width = D_00228700[168], height = D_00228700[169];
    int strips = width / 32;
    PacketWord *packet;
    PacketWord *vertices;
    int i;

    D_00249150[0] = 0x10000000 | (strips + 5);
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000000 | (strips + 5);
    D_00249150 += 4;

    packet = (PacketWord *)D_00249150;
    packet[0] = 0x1000000000000001UL;
    packet[1] = 14;
    packet[2] = 0x35801;
    packet[3] = 71;
    packet[4] = 0x2400000000000001UL;
    packet[5] = 16;
    packet[6] = 326;
    packet[7] = color;
    packet[8] = 0x2400000000000000UL | (strips | 0x8000);
    packet[9] = 68;

    /* One pair of packed coordinates for each complete 32-pixel strip. */
    i = 0;
    if (i < strips) {
        vertices = packet + 10;
        do {
            *vertices++ = (0x8000 - width * 8 + i * 512) | ((PacketWord)(0x8000 - height * 8) << 16);
            *vertices++ = (0x8000 - width * 8 + (i + 1) * 512) | ((PacketWord)(0x7ff0 + height * 8) << 16);
        } while (++i < strips);
    }
    D_00249150 += 20 + strips * 4;

    D_00249150[0] = 0x10000000;
    D_00249150[1] = 0;
    D_00249150[2] = 0x13000000;
    D_00249150[3] = 0;
    D_00249150 += 4;
}
