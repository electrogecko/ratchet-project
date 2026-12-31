extern int D_00245D30, D_00245D4C, D_00248088, D_0024808C, D_002481D8;
extern int D_001DA124;
extern int D_1FC5D0[];
extern char D_100AE0[];
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void levelRenderLoadingDynamicModels_Metropolis(void);
extern void vaSetupGifPaging_Metropolis(int value);
extern void runDeferredCallbacks_Metropolis(void);
extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long value);
extern void func_1264E0(int value);
extern void vaFlushPartDma_Metropolis(void);
extern void gfxKickVu1Microprogram_Metropolis(void *program);
extern void vaDoGifPaging_Metropolis(void);
extern void renderRunRegisteredDrawRoutines_Metropolis(void);
extern void renderFinishViewportPass_Metropolis(int value);
extern void loadingImageEmitPrimaryMainPacket_Metropolis(int value);
extern void loadingImageEmitPrimaryOverlayPacket_Metropolis(void);
extern void loadingImageEmitSecondaryPackets_Metropolis(int value);

void levelRenderLoadingSceneFrame_Metropolis(void)
{
    D_00245D30 = 0;
    renderRefreshProjectionScalars_Metropolis();
    renderRefreshCameraBasisVectors_Metropolis();
    if (D_001DA124 & 1)
        levelRenderLoadingDynamicModels_Metropolis();

    vaSetupGifPaging_Metropolis(1);
    if (D_00248088)
        runDeferredCallbacks_Metropolis();
    gfxEmitExtendedGifStatePacket_Metropolis();
    vaVU0_addGSRegister_Metropolis(8, 5);
    vaVU0_addGSRegister_Metropolis(71, 0x53001);
    func_1264E0(0);
    vaFlushPartDma_Metropolis();
    D_002481D8 = 9;
    vaVU0_addGSRegister_Metropolis(71, 0x5360B);
    gfxKickVu1Microprogram_Metropolis(D_100AE0);
    func_1264E0(0);
    vaDoGifPaging_Metropolis();

    if (D_0024808C) {
        vaSetupGifPaging_Metropolis(1);
        vaVU0_addGSRegister_Metropolis(78, (D_1FC5D0[2] >> 13) | 0x31000000 | 0x100000000UL);
        gfxEmitExtendedGifStatePacket_Metropolis();
        renderRunRegisteredDrawRoutines_Metropolis();
        vaVU0_addGSRegister_Metropolis(78, 0x31000000 | (D_1FC5D0[2] >> 13));
        vaDoGifPaging_Metropolis();
    }
    renderFinishViewportPass_Metropolis(0);
    if (D_00245D30) {
        loadingImageEmitPrimaryMainPacket_Metropolis(0);
        loadingImageEmitPrimaryOverlayPacket_Metropolis();
    }
    /* The primary packet calls can change the secondary request. */
    if (D_00245D4C) {
        loadingImageEmitSecondaryPackets_Metropolis(0);
        D_00245D4C = 0;
    }
}
