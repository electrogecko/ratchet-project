// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245E20;
extern void uiWidgetSetBaseSize_Metropolis(char *, float, float);

int uiFrameContainerSetSizeProperty_Metropolis(char *widget, float a, float b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245E20)) {
        uiWidgetSetBaseSize_Metropolis(widget, a, b);
        return 1;
    }
    return 0;
}
