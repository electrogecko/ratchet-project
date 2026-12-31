// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int D_001A4568[], g_modeOverlayPromptFlagsSource_Metropolis, D_00240578;
extern void modeOverlayClearAcceptCancelFlags_Metropolis(void);

void modeOverlayResolveQueuedReturn_Metropolis(void)
{
    if (D_001A4568[0] != 2) D_00240578 = 4;
    else if (g_modeOverlayPromptFlagsSource_Metropolis & 0x20) {
        modeOverlayClearAcceptCancelFlags_Metropolis();
        D_00240578 = 18;
    } else if (g_modeOverlayPromptFlagsSource_Metropolis & 0x2000) D_00240578 = 29;
}
