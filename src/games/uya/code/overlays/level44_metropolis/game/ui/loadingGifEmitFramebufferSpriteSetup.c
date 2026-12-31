// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long u64;

extern int D_001FC5D0[];

void loadingGifEmitFramebufferSpriteSetup_Metropolis(u64 **packet, int width, int height, int stride,
    int x, int y, int right, int bottom)
{
    /* Configure the frame, depth, scissor and test registers. */
    *(*packet)++ = 0x7000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
    *(*packet)++ = 0;
    *(*packet)++ = 25;
    *(*packet)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*packet)++ = 65;
    *(*packet)++ = ((long)D_001FC5D0[2] >> 13) | ((u64)stride << 16) | 0xff00000001000000UL;
    *(*packet)++ = 77;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 72;
    *(*packet)++ = (D_001FC5D0[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 79;
    *(*packet)++ = 0x80000000a4UL;
    *(*packet)++ = 67;

    /* Emit the two sprite corners. */
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 21776;
    *(*packet)++ = 838;
    *(*packet)++ = 0xffffffffUL;
    *(*packet)++ = x | ((u64)y << 16);
    *(*packet)++ = right | ((u64)bottom << 16);

    /* Finish the packet with the trailing register writes. */
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
    *(*packet)++ = (D_001FC5D0[2] >> 13) | 0x31000000;
    *(*packet)++ = 79;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
}
