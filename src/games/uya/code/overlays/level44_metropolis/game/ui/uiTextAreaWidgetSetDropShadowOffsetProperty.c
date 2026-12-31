// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245EE0;
extern void uiTextAreaWidgetSetDropShadowOffset_Metropolis(char *, float);

int uiTextAreaWidgetSetDropShadowOffsetProperty_Metropolis(char *widget, float a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245EE0)) {
        uiTextAreaWidgetSetDropShadowOffset_Metropolis(widget, a);
        return 1;
    }
    return 0;
}
