// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001D4BE0 D_001D5BCC

extern int D_001FC5DC[], D_00240474, D_001D4BE0;
extern int D_001D5BCC, D_0024145C, D_00243330;
extern unsigned int D_248240[], D_26E850[], D_271A70[], D_2712F0[];
extern unsigned int D_2B6F00[], D_2BE300[], D_2BDF00[], D_2B3360[], D_2B5160[], D_2B4B60[];
extern void trackRegisterStreamCallback_Metropolis(void);
extern void gfxConfigureFrameDmaBufferSize_Metropolis(void);
extern void levelInitMemoryLayout_Metropolis(void);
/* Signed fill arguments keep the single-instruction -1 used for all bits set. */
extern void memFill32_Metropolis(unsigned int *dst, int fill, int bytes);
extern void renderInitScreenProjectionDefaults_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void renderResetClipVolumeQueue_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void vaInitPartDispatchTable_Metropolis(void);
extern void gfxInstallDmaInterruptHandlers_Metropolis(void);
extern void mobyClearClassInstanceBuckets_Metropolis(void);
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern void levelInitNetworkDisabledHookNoop_Metropolis(void *arg);
extern void levelMarkVisitedAndRemember_Metropolis(int value);
extern int levelInitVisitedSceneHookReturnZero_Metropolis(void);

void levelInitRuntimeSystems_Metropolis(void)
{
    int scene, networked;

    trackRegisterStreamCallback_Metropolis();
    gfxConfigureFrameDmaBufferSize_Metropolis();
    levelInitMemoryLayout_Metropolis();
    D_00240474 = D_001D4BE0 = D_001FC5DC[0];
    memFill32_Metropolis(D_248240, 0x87654321, 16);
    memFill32_Metropolis(D_26E850, -1, 8192);
    memFill32_Metropolis(D_271A70, -1, 3840);
    memFill32_Metropolis(D_2712F0, 0, 240);
    memFill32_Metropolis(D_2B6F00, -1, 8192);
    memFill32_Metropolis(D_2BE300, -1, 2048);
    memFill32_Metropolis(D_2BDF00, 0, 128);
    memFill32_Metropolis(D_2B3360, -1, 4096);
    memFill32_Metropolis(D_2B5160, -1, 1024);
    memFill32_Metropolis(D_2B4B60, 0, 64);

    renderInitScreenProjectionDefaults_Metropolis();
    renderRefreshProjectionScalars_Metropolis();
    renderResetClipVolumeQueue_Metropolis();
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    vaInitPartDispatchTable_Metropolis();
    gfxInstallDmaInterruptHandlers_Metropolis();
    mobyClearClassInstanceBuckets_Metropolis();

    /* Both reads refer to the scene ID. Reload it after the hook. */
    networked = modeAllowsNetworkedGameplaySystems_Metropolis();
    scene = D_001D5BCC;
    if (!networked) {
        levelInitNetworkDisabledHookNoop_Metropolis((void *)scene);
        scene = D_0024145C;
    }
    if (scene) {
        levelMarkVisitedAndRemember_Metropolis(scene % 60);
        levelInitVisitedSceneHookReturnZero_Metropolis();
    }
    D_00243330 = 0;
}
