#include "metropolis_quadword.h"

extern unsigned *D_00249150;
extern UyaQuadword D_002445A0, D_002445B0;
extern int D_00240490, D_00240494;

extern int D_00240498, D_0024049C, D_0024805C, D_00248060;
extern unsigned char D_001A5A3D[];
static inline unsigned long vertex(int x, int y)
{
    return (unsigned long)x | ((unsigned long)y << 16) | 0xfffff300000000UL;
}

void renderTickMenuFadePanel_Metropolis(void)
{
    unsigned long *packet;
    int size;

    if (D_0024805C) {
        if (D_00248060 < 52)
            D_00248060++;
    } else if (D_00248060) {
        D_00248060--;
    } else {
        return;
    }
    if (!D_00248060 || D_001A5A3D[0])
        return;

    size = D_00248060 << 4;
    D_00249150[0] = 0x10000007;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;
    *(UyaQuadword *)D_00249150 = D_002445A0;
    *(short *)D_00249150 = 0x8001;
    D_00249150 += 4;
    packet = (unsigned long *)D_00249150;
    packet[0] = 0x104;
    packet[1] = 0x80000000UL;
    D_00249150 += 4;
    *(UyaQuadword *)D_00249150 = D_002445B0;
    *(short *)D_00249150 = 0x8008;
    D_00249150 += 4;
    packet = (unsigned long *)D_00249150;

    packet[0] = vertex(D_00240490, D_00240494);
    packet[1] = vertex(D_00240490, D_00240494 + size);
    packet[2] = vertex(D_00240498, D_00240494);
    packet[3] = vertex(D_00240498, D_00240494 + size);
    packet[4] = vertex(D_00240498, D_0024049C);
    packet[5] = vertex(D_00240498, D_0024049C - size);
    packet[6] = vertex(D_00240490, D_0024049C);
    packet[7] = vertex(D_00240490, D_0024049C - size);
    D_00249150 += 16;
}
