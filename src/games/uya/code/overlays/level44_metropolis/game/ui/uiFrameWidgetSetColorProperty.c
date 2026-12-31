// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA5F0;
extern void uiFrameWidgetSetCornerColors_Metropolis(char *, int, int, int, int);

int uiFrameWidgetSetColorProperty_Metropolis(char *widget, int a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA5F0)) {
        uiFrameWidgetSetCornerColors_Metropolis(widget, a, a, a, a);
        return 1;
    }
    return 0;
}
