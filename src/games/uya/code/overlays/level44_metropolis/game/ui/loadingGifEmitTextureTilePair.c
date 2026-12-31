// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long u64;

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

void loadingGifEmitTextureTilePair_Metropolis(u64 **packet, int texture, int width, int height, int buffer)
{
    int u = width << 4, v = height << 4;
    int right = u + 160, bottom = v + 160;
    int endU = (width + 1) << 4, endV = (height + 1) << 4;
    int tw, th;

    /* Draw with the original extents and clamp only the storage dimensions. */
    if (width < 64)
        width = 64;
    if (height < 64)
        height = 64;
    tw = exponent(width);
    th = exponent(height);

    *(*packet)++ = 0x5000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*packet)++ = 65;
    *(*packet)++ = (texture >> 8) | ((u64)(width >> 6) << 14) | ((u64)tw << 26) |
        ((u64)th << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (buffer >> 13) | ((u64)(width >> 6) << 16);
    *(*packet)++ = 77;
    *(*packet)++ = 96;
    *(*packet)++ = 21;
    *(*packet)++ = 5;
    *(*packet)++ = 9;

    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080UL;
    *(*packet)++ = 790;

    loadingGifEmitQuadStrip_Metropolis(packet, 160, 160, 0, 0, right, bottom, u, v);

    *(*packet)++ = 0x1000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 0;
    *(*packet)++ = 63;

    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = (buffer >> 8) | ((u64)(width >> 6) << 14) | ((u64)tw << 26) |
        ((u64)th << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (texture >> 13) | ((u64)(width >> 6) << 16);
    *(*packet)++ = 77;

    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080UL;
    *(*packet)++ = 790;

    loadingGifEmitQuadStrip_Metropolis(packet, 160, 160, 16, 16, right, bottom, endU, endV);

    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*packet)++ = 0;
    *(*packet)++ = 63;
}
