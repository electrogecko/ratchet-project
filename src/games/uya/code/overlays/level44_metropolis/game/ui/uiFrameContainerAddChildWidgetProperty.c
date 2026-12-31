// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA590;
extern int uiFrameContainerAddChildWidget_Metropolis(char *, void *);

int uiFrameContainerAddChildWidgetProperty_Metropolis(char *widget, void *a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA590)) {
        return uiFrameContainerAddChildWidget_Metropolis(widget, a);
    }
    return 0;
}
