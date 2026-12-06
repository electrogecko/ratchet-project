/* shelf-compile-profile: opt_stack_nosplit */
extern int D_0024057C;
void modeOverlayRequestAsyncSavePrompt_Metropolis(void);
void modeOverlayRequestAsyncLoadPrompt_Metropolis(void) {
    modeOverlayRequestAsyncSavePrompt_Metropolis();
    D_0024057C |= 0x4000;
}
