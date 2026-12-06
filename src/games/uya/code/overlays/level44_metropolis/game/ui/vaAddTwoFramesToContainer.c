/* shelf-compile-profile: opt_stack */

extern int vaAddFrameToContainer_Metropolis(void *, void *);

int vaAddTwoFramesToContainer_Metropolis(void *container, void *frameA, void *frameB)
{
    int r1 = vaAddFrameToContainer_Metropolis(container, frameA) != 0;
    int r2 = vaAddFrameToContainer_Metropolis(container, frameB) != 0;

    return r1 & r2;
}
