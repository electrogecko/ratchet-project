extern unsigned int *D_00249150;
extern unsigned int *D_0024904C;
extern int D_00240470;
extern int D_00249054;
extern void gfxBuildTerrainVisibilityScratch_Metropolis(void);
extern int gfxBuildAndSubmitTerrainVisibilityDma_Metropolis(int frame);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

void gfxFlushTerrainRenderDma_Metropolis(void)
{
    int count;
    unsigned int *link = D_00249150;

    D_00249150 += 4;
    D_0024904C[0] = 0x20000000;
    D_0024904C[1] = (unsigned int)D_00249150;
    D_0024904C[2] = 0;
    D_0024904C[3] = 0;

    gfxBuildTerrainVisibilityScratch_Metropolis();
    count = gfxBuildAndSubmitTerrainVisibilityDma_Metropolis(D_00240470);
    gfxEmitWorldGifStatePacket_Metropolis();
    if (count > D_00249054)
        D_00249054 = count;

    D_00249150[0] = 0x20000000;
    D_00249150[1] = (unsigned int)(D_0024904C + 4);
    D_00249150[2] = 0;
    D_00249150[3] = 0;
    D_00249150 += 4;

    /* Backpatch the skip tag after both packet writers have advanced the cursor. */
    link[0] = 0x20000000;
    link[1] = (unsigned int)D_00249150;
    link[2] = 0;
    link[3] = 0;
}
