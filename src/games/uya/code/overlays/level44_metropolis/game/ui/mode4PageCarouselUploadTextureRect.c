typedef unsigned long u64;
typedef unsigned int u32;

extern u32 *D_00249150;
extern int func_139EA0(void *, short, short, int, int, int, short, short);

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

u64 mode4PageCarouselUploadTextureRect_Metropolis(char *src, int address, int width, int height)
{
    int w, h, stride, bytes, n, offset = 0;

    w = 30 - leadingBits(width);
    h = 30 - leadingBits(height);
    if (width & (width - 1))
        w++;
    if (height & (height - 1))
        h++;

    /* Preserve the stride mask. For non-power-of-two widths this can
     * leave a partial final block, which still transfers 32 rows. */
    bytes = width * (height << 2);
    stride = width << 7;
    n = bytes - 1;
    bytes = (n + stride) & -stride;

    while (bytes > 0) {
        D_00249150[0] = 0x10000006;
        D_00249150[1] = 0;
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000006;
        D_00249150 += 4;

        func_139EA0(D_00249150, (address + offset) >> 8, width >> 6, 0, 0, 0, width, 32);
        D_00249150 += 24;

        D_00249150[0] = 0x30000000 | (stride >> 4);
        D_00249150[1] = (u32)(src + offset);
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000000 | (stride >> 4);
        D_00249150 += 4;
        offset += stride;
        bytes -= stride;
    }

    return (address >> 8) | ((u64)(width >> 6) << 14) | ((u64)w << 26) |
        ((u64)h << 30) | 0x400000000UL;
}
