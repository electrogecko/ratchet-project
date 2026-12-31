// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA5C0;
extern void uiWidgetSetAlignmentBits_Metropolis(char *, int, int);

int uiRectangleWidgetSetAlignmentProperty_Metropolis(char *widget, int a, int b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA5C0)) {
        uiWidgetSetAlignmentBits_Metropolis(widget, a, b);
        return 1;
    }
    return 0;
}
