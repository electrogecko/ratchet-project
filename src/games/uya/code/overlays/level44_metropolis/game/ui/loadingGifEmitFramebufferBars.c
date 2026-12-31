// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long u64;
extern int D_001FC5D0[];

void loadingGifEmitFramebufferBars_Metropolis(u64 **packet, int mode)
{
    *(*packet)++ = 0x8000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = (D_001FC5D0[1] >> 13) | 0x2080000 | 0x3fff00000000UL;
    *(*packet)++ = 77;
    *(*packet)++ = (D_001FC5D0[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 79;
    *(*packet)++ = 0x30000;
    *(*packet)++ = 72;
    *(*packet)++ = 0;
    *(*packet)++ = 25;
    *(*packet)++ = 0x33f000001ff0000UL;
    *(*packet)++ = 65;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
    *(*packet)++ = 0;
    *(*packet)++ = 21;

    /* The two modes write the register selector and texture in opposite orders. */
    if (mode) {
        *(*packet)++ = (D_001FC5D0[2] >> 8) | 0x2b220000 | 0x680000000UL;
        *(*packet)++ = 7;
    } else {
        *(*packet)++ = 7;
        *(*packet)++ = (D_001FC5D0[2] >> 8) | 0x2b220000 | 0xe80000000UL;
    }
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    if (mode)
        *(*packet)++ = 0x3f80000040808080UL;
    else
        *(*packet)++ = 0x3f80000080808080UL;
    *(*packet)++ = 790;
    *(*packet)++ = 0x4400000000008020UL;
    *(*packet)++ = 21331;

    /* Keep separate EE increments for the two texture edges and the
     * screen coordinates across all 32 bars. */
    {
        int x = 8;
        int topV = 0x80000;
        int bottomV = 0x34080000;
        int bottomY = 0x34000000;
        register int dx __asm__("$15") = 16;
        int i = 31;
        int right = 256;
        int v = 136;
        int u = 8;
        register int du __asm__("$12") = 256;
        register int dRight __asm__("$14") = 256;

        for (; i >= 0; i--) {
            *(*packet)++ = u | topV;
            *(*packet)++ = x << 4;
            *(*packet)++ = v | bottomV;
            *(*packet)++ = right | bottomY;
            v += du;
            u += du;
            right += dRight;
            x += dx;
        }
    }
}
