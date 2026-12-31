// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7298
extern int D_002405E8;
extern int D_00249144;
extern char D_001FE1A0[];
extern void (*D_00242B24)(int);
extern int D_00242B28;
extern int D_0025B820[];
extern int g_modeOverlayCurrentStreamState_Metropolis;
extern int D_001D7298;
extern void renderStepBlackFadeFrames_Metropolis(int);
extern void trackStartImmediate_Metropolis(int, int, int);
extern void trackPrimeQuickFadeScalars_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);

void modeResumeAfterLevelStream_Metropolis(void)
{
    if (D_002405E8 == 0)
    {
        D_002405E8 = 1;
    }
    renderStepBlackFadeFrames_Metropolis(4);
    trackStartImmediate_Metropolis(D_00249144, 1, 0x400);
    trackPrimeQuickFadeScalars_Metropolis();
    D_001FE1A0[0x43] |= 0x10;
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    if (D_00242B24 != 0)
    {
        if (D_0025B820[0] == 0 && g_modeOverlayCurrentStreamState_Metropolis != 2 && g_modeOverlayCurrentStreamState_Metropolis != 1)
        {
            D_00242B24(D_001D7298);
            D_00242B24 = 0;
            D_00242B28 = 0;
        }
    }
}
