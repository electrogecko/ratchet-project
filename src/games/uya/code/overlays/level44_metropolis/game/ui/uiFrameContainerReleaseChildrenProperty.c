// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245E20;
extern void uiFrameContainerReleaseChildren_Metropolis(char *);

int uiFrameContainerReleaseChildrenProperty_Metropolis(char *widget)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245E20)) {
        uiFrameContainerReleaseChildren_Metropolis(widget);
        return 1;
    }
    return 0;
}
