/* shelf-compile-profile: opt_stack_nosplit */
extern int D_002412AC;
void mobyBuildAndDispatchActiveUpdateChain_Metropolis(void);
void levelEntryTickFrameCounter_Metropolis(void) {
    mobyBuildAndDispatchActiveUpdateChain_Metropolis();
    D_002412AC++;
}
