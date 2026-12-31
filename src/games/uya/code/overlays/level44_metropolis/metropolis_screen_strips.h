#ifndef UYA_METROPOLIS_SCREEN_STRIPS_H
#define UYA_METROPOLIS_SCREEN_STRIPS_H

typedef unsigned long PacketWord;
extern unsigned int *D_00249150;
extern void vaVU0_addGSRegister_Metropolis(int index, PacketWord value);

static inline void emitScreenStrips(int width, int height, int mask)
{
    int strips = width / 32;
    PacketWord *packet;
    PacketWord *vertices;
    int i;

    vaVU0_addGSRegister_Metropolis(66, mask ? 100 : 0x800000004aUL);
    D_00249150[0] = 0x10000000 | (strips + 5);
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000000 | (strips + 5);
    D_00249150 += 4;

    packet = (PacketWord *)D_00249150;
    packet[0] = 0x1000000000000001UL;
    packet[1] = 14;
    packet[2] = mask ? 0x35001 : 0x32003;
    packet[3] = 71;
    packet[4] = mask ? 0x2400000000008001UL : 0x2400000000000001UL;
    packet[5] = 16;
    packet[6] = 326;
    packet[7] = mask ? 0x80808080UL : 0x80008080UL;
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
}

#endif
