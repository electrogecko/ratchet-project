// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void loadingGifEmitScaledSpriteCore_Metropolis(unsigned long **, int, int, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int, int);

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

void loadingGifEmitScaledSprite_Metropolis(unsigned long **packet, int texture, int w, int h, int buffer, int width, int height)
{
    int u = w << 4;
    int v = h << 4;
    int right = (width << 4) + 152;
    int bottom = (height << 4) + 152;
    int x, y, left, top;

    if (w < 64)
        w = 64;
    if (h < 64)
        h = 64;

    if (width < 64)
        width = 64;
    if (height < 64)
        height = 64;
    left = 152;
    top = 152;
    x = exponent(w);
    y = exponent(h);

    loadingGifEmitScaledSpriteCore_Metropolis(packet, texture, w, h, w >> 6, x, y, buffer,
        width, height, width >> 6, left, top, right, bottom, 0, 0, u, v);
}
