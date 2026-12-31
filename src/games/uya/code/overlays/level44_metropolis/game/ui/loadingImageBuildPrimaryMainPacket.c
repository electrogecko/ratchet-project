typedef unsigned long u64;

extern u64 D_00229590[];
extern int D_00241608, D_0024160C, D_00241610, D_00241618, D_0024161C, D_00241624, D_00241628,
        D_002415F8;
extern int D_001DA4A8, D_001DA4AC, D_001DA4B0, D_001DA4B4;
extern unsigned char D_001DA4C8;

extern void loadingGifEmitHorizontalUvStrip_Metropolis(u64 **, int, int, int, int, int);
extern void loadingGifEmitQuadStrip_Metropolis(u64 **, int, int, int, int, int, int, int, int);
extern void loadingGifEmitTilePair256_Metropolis(u64 **, int, int);
extern void loadingGifEmitScaledSprite_Metropolis(u64 **, int, int, int, int, int, int);
extern void loadingGifEmitTilePair128_Metropolis(u64 **, int, int);
extern void loadingGifEmitTilePair64_Metropolis(u64 **, int, int);
extern void loadingGifEmitTintedSprite_Metropolis(u64 **, int, int, int, int, int, int, int, int,
        int, int, int, int);
extern void loadingGifEmitSmallSpriteVariant_Metropolis(u64 **, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int);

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

void loadingImageBuildPrimaryMainPacket_Metropolis(void)
{
    u64 *start = D_00229590;
    u64 *p = start;
    int tw, th;

    /* Initialize the drawing area and clear the first buffer. */
    *p++ = 0x5000000000000001UL;
    *p++ = 0xeeeeeeeeeeeeeeeeUL;
    *p++ = 0;
    *p++ = 63;
    *p++ = 0xa0000000a0UL;
    *p++ = 25;
    *p++ = 0x100000000UL;
    *p++ = 79;
    *p++ = 96;
    *p++ = 21;
    *p++ = 5;
    *p++ = 9;
    *p++ = 0x3000000000000001UL;
    *p++ = 0xeeeeeeeeeeeeeeeeUL;
    *p++ = (D_0024161C >> 13) | 0x40000;
    *p++ = 77;
    *p++ = 0xff000000ff0000UL;
    *p++ = 65;
    *p++ = 0x3040c;
    *p++ = 72;
    *p++ = 0x2400000000000001UL;
    *p++ = 1;
    *p++ = 0;
    *p++ = 774;
    loadingGifEmitHorizontalUvStrip_Metropolis(&p, 160, 160, 4256, 4256, 0);

    *p++ = 0x5000000000000001UL;
    *p++ = 0xeeeeeeeeeeeeeeeeUL;
    tw = exponent(D_00241608);
    th = exponent(D_0024160C);
    *p++ = ((long)D_00241618 >> 8) | (((long)D_00241608 >> 6) << 14) | ((u64)tw << 26) | ((u64)th
        << 30) | 0x400000000UL;
    *p++ = 7;
    *p++ = (D_0024161C >> 13) | 0x40000;
    *p++ = 77;
    *p++ = 0xff000000ff0000UL;
    *p++ = 65;
    *p++ = 0x3040d;
    *p++ = 72;
    *p++ = 0x8000000088UL;
    *p++ = 67;
    *p++ = 0x2400000000000001UL;
    *p++ = 1;
    *p++ = D_001DA4A8 | ((u64)D_001DA4AC << 8) | ((u64)D_001DA4B0 << 16) | ((u64)D_001DA4B4 << 24);
    *p++ = 790;
    loadingGifEmitQuadStrip_Metropolis(&p, 152, 152, 0, 0, 4248, 4248, D_00241608 << 4, D_0024160C
        << 4);
    *p++ = 0x1000000000008001UL;
    *p++ = 0xeeeeeeeeeeeeeeeeUL;
    *p++ = 0;
    *p++ = 63;
    *p++ = 0x1000000000000001UL;
    *p++ = 0xeeeeeeeeeeeeeeeeUL;
    *p++ = 0x30802;
    *p++ = 72;

    /* The pass count is sampled again after the first 128-pixel pair. */
    if (D_001DA4C8 == 1) {
        loadingGifEmitTilePair256_Metropolis(&p, D_0024161C, D_00241628);
        loadingGifEmitTilePair256_Metropolis(&p, D_0024161C, D_00241628);
    }
    loadingGifEmitScaledSprite_Metropolis(&p, D_0024161C, 256, 256, D_00241628, 128, 128);
    loadingGifEmitTilePair128_Metropolis(&p, D_00241628, D_00241624);
    if (D_001DA4C8 == 1)
        loadingGifEmitTilePair128_Metropolis(&p, D_00241628, D_00241624);
    loadingGifEmitScaledSprite_Metropolis(&p, D_00241624, 128, 128, D_00241628, 64, 64);
    loadingGifEmitTilePair64_Metropolis(&p, D_00241628, D_00241624);
    loadingGifEmitTilePair64_Metropolis(&p, D_00241628, D_00241624);
    loadingGifEmitTilePair64_Metropolis(&p, D_00241628, D_00241624);
    loadingGifEmitTintedSprite_Metropolis(&p, D_00241624, 64, 64, 1, 160, 160, 1184, 1184, 0, 0,
        0, 0);
    loadingGifEmitTintedSprite_Metropolis(&p, D_00241610, 64, 64, 1, 160, 160, 1184, 1184, 0, 0,
        0, 0);
    loadingGifEmitSmallSpriteVariant_Metropolis(&p, D_00241628, 64, 64, 1, 6, 6, D_00241624, 64,
        64, 1, 160, 160, 1184, 1184, 0, 0, 1024, 1024, 16, 0, 1040, 1024, 0, 16, 1024, 1040, 16,
        16, 1040, 1040);
    loadingGifEmitSmallSpriteVariant_Metropolis(&p, D_00241624, 64, 64, 1, 6, 6, D_00241610, 64,
        64, 1, 160, 160, 1184, 1184, 0, 0, 1024, 1024, 16, 0, 1040, 1024, 0, 16, 1024, 1040, 16,
        16, 1040, 1040);

    D_002415F8 = (char *)p - (char *)start;
}
