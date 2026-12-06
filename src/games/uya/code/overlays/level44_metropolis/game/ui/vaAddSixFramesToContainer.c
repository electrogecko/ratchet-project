/* shelf-compile-profile: opt_stack_nosplit */
extern int vaAddFrameToContainer_Metropolis(void *a0, void *a1);

int vaAddSixFramesToContainer_Metropolis(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, void *t2) {
    int r0 = vaAddFrameToContainer_Metropolis(a0, a1) != 0;
    int r1 = vaAddFrameToContainer_Metropolis(a0, a2) != 0;
    int r2, r3, r4, r5;
    r0 = r0 & r1;
    r2 = vaAddFrameToContainer_Metropolis(a0, a3) != 0;
    r0 = r0 & r2;
    r3 = vaAddFrameToContainer_Metropolis(a0, t0) != 0;
    r0 = r0 & r3;
    r4 = vaAddFrameToContainer_Metropolis(a0, t1) != 0;
    r0 = r0 & r4;
    r5 = vaAddFrameToContainer_Metropolis(a0, t2) != 0;
    return r0 & r5;
}
