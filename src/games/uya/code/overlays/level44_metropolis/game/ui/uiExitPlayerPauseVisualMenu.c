extern void vaClearLayerInActiveGroup_Metropolis(int a0);
extern void uiExitPlayerPauseVisualNoop_Metropolis(void);
extern void assetPumpTransfersUntilIdle_Metropolis(int a0);
void uiExitPlayerPauseVisualMenu_Metropolis(void) {
    vaClearLayerInActiveGroup_Metropolis(16);
    vaClearLayerInActiveGroup_Metropolis(17);
    vaClearLayerInActiveGroup_Metropolis(20);
    uiExitPlayerPauseVisualNoop_Metropolis();
    assetPumpTransfersUntilIdle_Metropolis(1);
}
