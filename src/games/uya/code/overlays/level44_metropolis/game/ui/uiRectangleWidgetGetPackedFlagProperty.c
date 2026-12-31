// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA5C0;
extern int uiWidgetHasPackedFlag_Metropolis(char *, int);

int uiRectangleWidgetGetPackedFlagProperty_Metropolis(char *widget, int a, unsigned char *b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA5C0)) {
        *b = uiWidgetHasPackedFlag_Metropolis(widget, a);
        return 1;
    }
    return 0;
}
