extern void vaClearLayerInActiveGroup_Metropolis(int a0);
extern void uiExitPauseControlsMissionDef_Metropolis(void);
extern void assetPumpTransfersUntilIdle_Metropolis(int a0);
void uiExitPlayerPauseControlsMenu_Metropolis(void) {
    vaClearLayerInActiveGroup_Metropolis(16);
    vaClearLayerInActiveGroup_Metropolis(17);
    vaClearLayerInActiveGroup_Metropolis(20);
    uiExitPauseControlsMissionDef_Metropolis();
    assetPumpTransfersUntilIdle_Metropolis(1);
}
