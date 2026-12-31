// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA650;
extern void uiTextAreaWidgetGetDropShadowOffset_Metropolis(char *, float *);

int uiTextAreaWidgetGetDropShadowOffsetProperty_Metropolis(char *widget, float *a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA650)) {
        uiTextAreaWidgetGetDropShadowOffset_Metropolis(widget, a);
        return 1;
    }
    return 0;
}
