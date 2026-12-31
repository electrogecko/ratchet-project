// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long u64;

extern int D_00240490, D_00240494, D_00241608, D_0024160C;
extern void loadingGifEmitQuadStrip_Metropolis(u64 **, int, int, int, int, int, int, int, int);

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

static inline int exponent(int size)
{
    if (size & (size - 1))
        return 31 - leadingBits(size);
    return 30 - leadingBits(size);
}

void loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(u64 **packet, int texture, int width, int height, int a, int b, int alpha)
{
    int u = (width << 4) + 8;
    int v = (height << 4) + 8;
    int tw, th, x, y, z;

    /* Draw with the original extents and clamp only the storage dimensions. */
    if (width < 64)
        width = 64;
    if (height < 64)
        height = 64;
    tw = exponent(width);
    th = exponent(height);

    if (a) {
        x = 2; y = 2; z = 1;
    } else if (b) {
        x = 1; y = 1; z = 1;
    } else {
        x = 2; y = 2; z = 2;
    }

    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xeeee;
    *(*packet)++ = ((u64)x << 2) | ((u64)y << 4) | ((u64)z << 6) | ((u64)alpha << 32);
    *(*packet)++ = 66;
    *(*packet)++ = 5;
    *(*packet)++ = 8;
    *(*packet)++ = (texture >> 8) | ((u64)(width >> 6) << 14) | ((u64)tw << 26) |
        ((u64)th << 30) | 0x400000000UL;
    *(*packet)++ = 6;
    *(*packet)++ = 0x31001;
    *(*packet)++ = 71;

    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080UL;
    *(*packet)++ = 342;

    loadingGifEmitQuadStrip_Metropolis(packet, D_00240490 - 8, D_00240494 - 8, 8, 8,
        (D_00241608 << 4) + D_00240490 - 8, (D_0024160C << 4) + D_00240494 - 8, u, v);

    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 14;
    *(*packet)++ = 0;
    *(*packet)++ = 63;

    *(*packet)++ = 0x1400000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 96;
    *(*packet)++ = 20;
}
