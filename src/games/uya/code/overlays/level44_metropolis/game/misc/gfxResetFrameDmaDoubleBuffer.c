// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_0025B940[];
extern int g_gfxFrameDmaBufs_Metropolis[];
extern int D_00249150;
extern int D_001DD8CC;
extern void gfxUpdateFrameDmaBufferBounds_Metropolis(void);

void gfxResetFrameDmaDoubleBuffer_Metropolis(void)
{
    g_gfxFrameDmaBufs_Metropolis[0] = D_0025B940[3];
    g_gfxFrameDmaBufs_Metropolis[1] = D_0025B940[4];
    D_00249150 = g_gfxFrameDmaBufs_Metropolis[0];
    D_001DD8CC = 0;
    gfxUpdateFrameDmaBufferBounds_Metropolis();
}
