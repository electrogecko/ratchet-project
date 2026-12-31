// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245E20;
extern void uiFrameContainerSetNormalizedChildRect_Metropolis(char *, float, float, float, float);

int uiFrameContainerSetNormalizedChildRectProperty_Metropolis(char *widget, float a, float b, float c, float d)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245E20)) {
        uiFrameContainerSetNormalizedChildRect_Metropolis(widget, a, b, c, d);
        return 1;
    }
    return 0;
}
