extern int D_00240470;
extern char *D_00249150;
extern char D_003B8C60[], D_003B8CD0[];
extern void memCopy_Metropolis(void *, void *, int);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

int vaLoadPalToGs_Metropolis(int palAddr, int fmt)
{
    int slot = D_00240470 >> 8;
    char *p;
    if (fmt == 0x14)
    {
        memCopy_Metropolis(D_00249150, D_003B8C60, 0x70);
        D_00240470 += 0x100;
    }
    else
    {
        memCopy_Metropolis(D_00249150, D_003B8CD0, 0x70);
        D_00240470 += 0x400;
    }
    p = D_00249150;
    *(int *)(p + 0x64) = palAddr;
    *(short *)(p + 0x24) = slot;
    D_00249150 += 0x70;
    gfxEmitWorldGifStatePacket_Metropolis();
    return slot;
}
