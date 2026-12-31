typedef struct Packet { unsigned int words[4]; } Packet;

extern Packet *D_00249150;
extern Packet *D_00248F90;
extern int D_00240470;
extern int D_00240474;
extern unsigned char D_2B4D60[];
extern void func_1264E0(int value);
extern void gfxBuildWorldGeometryScratchContext_Metropolis(void);
extern void memOrBlock16_Metropolis(void *block, int scratchOffset, int quadwordCount);
extern void gfxFlushWorldGeometryDmaChain_Metropolis(void);

void gfxRenderWorldGeometryPass_Metropolis(void)
{
    D_00248F90 = D_00249150++;
    D_00240470 = D_00240474;
    func_1264E0(0);
    gfxBuildWorldGeometryScratchContext_Metropolis();
    memOrBlock16_Metropolis(D_2B4D60, 0x3200, 0x40);
    gfxFlushWorldGeometryDmaChain_Metropolis();
}
