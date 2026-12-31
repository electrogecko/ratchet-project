// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA5F0;
extern void uiFrameWidgetSetFrameId_Metropolis(char *, int);

int uiFrameWidgetSetFrameIdProperty_Metropolis(char *widget, int a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA5F0)) {
        uiFrameWidgetSetFrameId_Metropolis(widget, a);
        *(short *)(widget + 74) = 0;
        return 1;
    }
    return 0;
}
