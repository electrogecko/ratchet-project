/* shelf-compile-profile: g8_opt_stack */

struct Mode4State_Metropolis {
    char pad0[24];
    int f18;
    char pad1[40 - 28];
    short f28;
};

extern struct Mode4State_Metropolis g_mode4State_Metropolis;
extern int D_001D4BE4;
extern int g_modeOverlayPromptFlags_Metropolis;
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void gfxConfigureFrameDmaBufferSize_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int);
extern int vaModeIsPendingChange_Metropolis(int);

void mode4PageCarouselLeave_Metropolis(void) {
    gfxWaitFrameDmaMask_Metropolis(1);
    gfxConfigureFrameDmaBufferSize_Metropolis();
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    D_001D4BE4 = g_mode4State_Metropolis.f18;
    renderStepBlackFadeFrames_Metropolis(30);
    if (vaModeIsPendingChange_Metropolis(4) && (g_modeOverlayPromptFlags_Metropolis & 1)) {
        g_mode4State_Metropolis.f28 = 0;
    }
}
