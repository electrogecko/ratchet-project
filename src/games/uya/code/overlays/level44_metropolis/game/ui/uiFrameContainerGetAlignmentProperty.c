// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA590;
extern void uiWidgetGetAlignmentBits_Metropolis(char *, int *, int *);

int uiFrameContainerGetAlignmentProperty_Metropolis(char *widget, int *a, int *b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA590)) {
        uiWidgetGetAlignmentBits_Metropolis(widget, a, b);
        return 1;
    }
    return 0;
}
