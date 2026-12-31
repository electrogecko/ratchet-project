// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DD8B0
extern unsigned char D_001FE1A0[0x50];
extern short D_00225828[16];
extern int D_00249130;
extern int D_00249134;
extern int D_00249138;
extern int D_0024913C;
extern int D_00249144;
extern int D_001DD8B0;
extern void func_194CB8(int, int, int, int, int);
extern void func_1264E0(int);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int);
extern void levelStreamClearPendingUiSelection_Metropolis(void);

void modeBeginLevelStream_Metropolis(int a0, int a1, int a2, int a3, int a4)
{
    D_001FE1A0[0x43] |= 8;
    func_194CB8(2, 0, 0, 0, 0);
    func_1264E0(0);
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();
    D_00249130 = a0;
    D_00249144 = D_00225828[0];
    D_00249134 = a1;
    D_00249138 = a2;
    D_0024913C = a3;
    D_001DD8B0 = a4;
    renderStepBlackFadeFrames_Metropolis(4);
    levelStreamClearPendingUiSelection_Metropolis();
}
