// shelf-compile-profile: g8_quadframe_leaf_ps2eeas

typedef unsigned long u64;

extern int D_001FC5D0[];

void loadingGifEmitFramebufferMask_Metropolis(u64 **packet, int width, int height, int stride,
    int x, int y, int right, int bottom, int z)
{
    /* Configure the frame, depth, scissor and test registers. */
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 238;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
    *(*packet)++ = (D_001FC5D0[2] >> 13) | 0x31000000;
    *(*packet)++ = 79;
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 0;
    *(*packet)++ = 25;
    *(*packet)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*packet)++ = 65;
    *(*packet)++ = ((long)D_001FC5D0[1] >> 13) | ((u64)stride << 16) | 0xffffff00000000UL;
    *(*packet)++ = 77;
    *(*packet)++ = 0x70802;
    *(*packet)++ = 72;

    /* Emit the two sprite corners. */
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 21776;
    *(*packet)++ = 774;
    *(*packet)++ = 0xffffff;
    *(*packet)++ = x | ((u64)y << 16) | ((u64)z << 32);
    *(*packet)++ = right | ((u64)bottom << 16) | ((u64)z << 32);

    /* Finish the packet with the trailing register writes. */
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 14;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
}
