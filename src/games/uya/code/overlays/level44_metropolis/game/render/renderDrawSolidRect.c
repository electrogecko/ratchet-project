// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned *D_00249150;
extern UyaQuadword D_002445A0, D_002445B0;
extern int D_00240490, D_00240494;

static inline unsigned long vertex(int x, int y)
{
    return (unsigned long)((x << 4) + D_00240490 - 8) |
           ((unsigned long)((y << 4) + D_00240494 - 8) << 16) |
           0xfffff000000000UL;
}

void renderDrawSolidRect_Metropolis(int top, int bottom, int left, int right, unsigned long color)
{
    unsigned long *packet;

    D_00249150[0] = 0x10000005;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000005;
    D_00249150 += 4;

    *(UyaQuadword *)D_00249150 = D_002445A0;
    *(short *)D_00249150 = 0x8001;
    D_00249150 += 4;

    packet = (unsigned long *)D_00249150;
    packet[0] = 0x144;
    packet[1] = color;
    D_00249150 += 4;

    *(UyaQuadword *)D_00249150 = D_002445B0;
    *(short *)D_00249150 = 0x8004;
    D_00249150 += 4;

    packet = (unsigned long *)D_00249150;
    packet[0] = vertex(left, top);
    packet[1] = vertex(right, top);
    packet[2] = vertex(left, bottom);

    packet[3] = vertex(right, bottom);
    D_00249150 += 8;
}
