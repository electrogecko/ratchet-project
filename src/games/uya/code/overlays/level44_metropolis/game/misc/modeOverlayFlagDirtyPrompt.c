/* shelf-compile-profile: shared */

extern int D_001D4CEC;
extern int D_001A46A8[3];

void modeOverlayFlagDirtyPrompt_Metropolis(void) {
    int v = *(int *)0x0024057C;
    D_001A46A8[0] = 0;
    D_001D4CEC = v | 0x800;
}

void modeOverlayFlagForceAccept_Metropolis(void) {
    int v = *(int *)0x0024057C;
    D_001D4CEC = v | 0x2000;
}
