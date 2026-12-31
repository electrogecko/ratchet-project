// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245EE0;
extern void uiTextAreaWidgetSetScrollOffset_Metropolis(char *, float, float, int);

int uiTextAreaWidgetSetAltScrollOffsetProperty_Metropolis(char *widget, float a, float b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245EE0)) {
        uiTextAreaWidgetSetScrollOffset_Metropolis(widget, a, b, 1);
        return 1;
    }
    return 0;
}
