extern unsigned int *D_00249150;
extern unsigned int *D_00248F90;
extern int D_00240470;
extern int D_00248F94;
extern int gfxDrawWorldGeometryBuckets_Metropolis(int frame);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

void gfxFlushWorldGeometryDmaChain_Metropolis(void)
{
    int count;
    unsigned int *link = D_00249150;

    D_00249150 += 4;
    D_00248F90[0] = 0x20000000;
    D_00248F90[1] = (unsigned int)D_00249150;
    D_00248F90[2] = 0;
    D_00248F90[3] = 0;

    count = gfxDrawWorldGeometryBuckets_Metropolis(D_00240470);
    gfxEmitWorldGifStatePacket_Metropolis();
    if (count > D_00248F94)
        D_00248F94 = count;

    D_00249150[0] = 0x20000000;
    D_00249150[1] = (unsigned int)(D_00248F90 + 4);
    D_00249150[2] = 0;
    D_00249150[3] = 0;
    D_00249150 += 4;

    /* Backpatch the skip tag after both packet writers have advanced the cursor. */
    link[0] = 0x20000000;
    link[1] = (unsigned int)D_00249150;
    link[2] = 0;
    link[3] = 0;
}
