// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern unsigned *D_00249150;
extern UyaQuadword D_002445C0;
extern int D_00240490, D_00240494;

void vaDrawSprite_Metropolis(float x, float y, float w, float h, int u, int v, int du, int dv,
        unsigned long color, unsigned long texture)
{
    unsigned long *packet;
    int endV, endU;
    int ox = D_00240490, oy = D_00240494;
    int left = (int)(x * 16.f) + ox - 8;
    int right = (int)((x + w) * 16.f) + ox - 8;
    int top = (int)(y * 16.f) + oy - 8;
    int bottom = (int)((y + h) * 16.f) + oy - 8;

    D_00249150[0] = 0x10000007;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;

    *(UyaQuadword *)D_00249150 = D_002445C0;
    D_00249150 += 4;

    packet = (unsigned long *)D_00249150;
    packet[0] = texture;
    endU = u + du;
    endV = v + dv;
    packet[1] = 340;
    packet[2] = color;

    packet[3] = (v << 20) + (u << 4);
    packet[4] = left | ((unsigned long)top << 16) | 0xfffff000000000UL;
    packet[5] = (v << 20) + (endU << 4);
    packet[6] = right | ((unsigned long)top << 16) | 0xfffff000000000UL;
    packet[7] = (endV << 20) + (u << 4);
    packet[8] = left | ((unsigned long)bottom << 16) | 0xfffff000000000UL;
    packet[9] = (endV << 20) + (endU << 4);
    packet[10] = right | ((unsigned long)bottom << 16) | 0xfffff000000000UL;
    packet[11] = 0;

    D_00249150 += 24;
}
