// shelf-compile-profile: g8_opt_stack_noczd_displaystrips_ps2eeas_g8

typedef unsigned long u64;

typedef struct { // 0x15c
    /* 0x000 */ char pad[336];
    /* 0x150 */ short width;
    /* 0x152 */ short height;
    /* 0x154 */ short format;
    /* 0x156 */ short base;
    /* 0x158 */ short unused;
    /* 0x15a */ short lines;
} Image;

extern u64 D_002290A0[];
extern unsigned char D_001A5A3D[];
extern Image *D_00240588;
extern int D_00241520;

void renderEmitGsDisplayPacket_Metropolis(int override, int wide)
{
    u64 *p = D_002290A0;
    int half, i, next, left, right;

    p[0] = 0x308b400000000001UL;
    p[1] = 3822;
    p[2] = 0x30000;
    p[4] = 0x100000261UL;
    p[5] = 20;
    p[3] = 71;
    p[6] = ((u64)D_00240588->base << 5) | ((u64)((D_00240588->width >> 6) & 63) << 14) |
        ((u64)D_00240588->format << 20) | 0xea8000000UL;
    p[7] = 6;
    p[8] = 0x4400000000008010UL;
    p[9] = 21331;

    if (!override)
        wide = D_001A5A3D[0] != 0;
    half = D_00240588->lines;
    if (wide)
        half <<= 3;
    else
        half = (half * 115 / 160) << 3;

    /* Each strip contributes two texture and screen coordinate pairs. */
    p += 10;
    left = 32760 - half;
    right = 32760 + half;

    for (i = 0; i < 16;) {
        if (D_00241520) {
            int x = i * 640;

            __asm__ ("" : "+r"(i));
            *p++ = i * D_00240588->width;
            *p++ = (27640 + x) | ((u64)left << 16);
            next = i + 1;
            *p++ = (next * D_00240588->width) | 0x1a000000;
            __asm__ ("" : : "r"(p));
            *p++ = (27640 + next * 640) | ((u64)right << 16);
            i = next;
        } else {
            __asm__ ("" : "+r"(i));
            *p++ = i * D_00240588->width;
            *p++ = (28664 + i * 512) | ((u64)left << 16);
            next = i + 1;
            *p++ = (next * D_00240588->width) | 0x1a000000;
            *p++ = (28664 + next * 512) | ((u64)right << 16);
            i = next;
        }
    }
}
