/* shelf-compile-profile: opt_stack_nosplit */
extern void *D_00249290;
int streamScratchHasEnoughBuffered_Metropolis(void *);

int streamScratchReadyWrapper_Metropolis(void) {
    return streamScratchHasEnoughBuffered_Metropolis(D_00249290);
}
