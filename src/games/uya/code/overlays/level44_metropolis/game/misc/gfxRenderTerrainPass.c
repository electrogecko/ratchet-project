// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D4BE0
extern int D_00240474;
extern int D_001D4BE0;
extern char *D_00249150;
extern char D_001159B0[];
extern char D_00100AE0[];
extern char D_00244860[];
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void func_1264E0(int);
extern void gfxBuildTerrainRenderBuckets_Metropolis(void);
extern void gfxFlushTerrainKickAndGifState_Metropolis(void);
extern void gfxCompactTerrainRenderBuckets_Metropolis(void);
extern void gfxKickVu1Microprogram_Metropolis(void *);
extern void gfxEmitTerrainBucketDma_Metropolis(void);
extern void gfxEmitTerrainPostBucketDma_Metropolis(void);
extern void memCopyBlock16_Metropolis(void *, void *, int);

void gfxRenderTerrainPass_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x47, 0x5340BUL);
    D_001D4BE0 = D_00240474;
    func_1264E0(0);
    gfxBuildTerrainRenderBuckets_Metropolis();
    gfxFlushTerrainKickAndGifState_Metropolis();
    func_1264E0(0);
    gfxCompactTerrainRenderBuckets_Metropolis();
    gfxKickVu1Microprogram_Metropolis(D_001159B0);
    gfxEmitTerrainBucketDma_Metropolis();
    gfxEmitTerrainPostBucketDma_Metropolis();
    gfxKickVu1Microprogram_Metropolis(D_00100AE0);
    memCopyBlock16_Metropolis(D_00249150, D_00244860, 0x20);
    D_00249150 += 0x20;
}
