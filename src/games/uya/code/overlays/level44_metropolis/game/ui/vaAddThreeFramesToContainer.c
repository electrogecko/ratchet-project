/* shelf-compile-profile: opt_stack_nosplit */
extern int vaAddFrameToContainer_Metropolis(void *a0, void *a1);

int vaAddThreeFramesToContainer_Metropolis(void *a0, void *a1, void *a2, void *a3) {
    int r0 = vaAddFrameToContainer_Metropolis(a0, a1) != 0;
    int r1 = vaAddFrameToContainer_Metropolis(a0, a2) != 0;
    int r2;
    r0 = r0 & r1;
    r2 = vaAddFrameToContainer_Metropolis(a0, a3) != 0;
    return r0 & r2;
}
