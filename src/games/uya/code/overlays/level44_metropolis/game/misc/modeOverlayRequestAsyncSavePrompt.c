// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7954 D_001D7958 D_001D795C D_001D7960 D_001D7964 D_001D7968 D_001DCC60
extern int D_1A4560[];
extern int D_001D7954, D_001D7958, D_001D795C, D_001D7960, D_001D7964, D_001D7968;
extern char D_001DCC60;
extern char D_002484F8;
extern int D_0024057C;
extern void modeOverlayClearAcceptCancelFlags_Metropolis(void);

void modeOverlayRequestAsyncSavePrompt_Metropolis(int a0, int a1, int a2)
{
    D_001D7954 = a0;
    D_001D7958 = a2;
    D_001D7968 = a1;
    D_1A4560[0x148 / 4] = 0;
    D_001D795C = 0;
    D_001D7960 = 0;
    D_001D7964 = 0;
    D_002484F8 = 0;
    D_001DCC60 = 0;
    modeOverlayClearAcceptCancelFlags_Metropolis();
    D_1A4560[4] = 0;
    D_0024057C &= ~4;
    D_0024057C |= 2;
    D_0024057C &= ~0x40;
    D_0024057C &= ~0x10;
    D_0024057C &= ~0x4000;
}
