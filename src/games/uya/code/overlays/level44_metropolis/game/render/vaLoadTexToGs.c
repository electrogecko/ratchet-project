extern unsigned *D_00249150;
extern int D_00240470;
extern char D_003B8B80[], D_003B8BF0[];
extern void *memCopy_Metropolis(void *, const void *, int);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

int vaLoadTexToGs_Metropolis(void *data, int w, int h, int format)
{
    int shift = w - 6;
    int size, base;
    unsigned *packet;

    if (shift < 0)
        shift = 0;
    shift = 1 << shift;
    size = (1 << (w + h)) >> 4;
    if (format == 20) {
        size >>= 1;
        memCopy_Metropolis(D_00249150, D_003B8B80, 112);
    } else {
        memCopy_Metropolis(D_00249150, D_003B8BF0, 112);
    }

    base = D_00240470;
    D_00240470 += size << 4;
    base >>= 8;

    packet = D_00249150;
    ((unsigned char *)packet)[38] = shift;
    packet[25] = (unsigned)data;
    ((unsigned short *)packet)[18] = base;
    packet[12] = 1 << w;
    packet[13] = 1 << h;
    packet[20] = size | 0x8000;
    packet[24] = 0x30000000 | size;
    packet[27] = 0x50000000 | size;
    D_00249150 += 28;
    gfxEmitWorldGifStatePacket_Metropolis();
    return base;
}
