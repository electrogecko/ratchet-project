// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245EE0;
extern void uiWidgetSetBasePosition_Metropolis(char *, float, float);

int uiTextAreaWidgetSetPositionProperty_Metropolis(char *widget, float a, float b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245EE0)) {
        uiWidgetSetBasePosition_Metropolis(widget, a, b);
        return 1;
    }
    return 0;
}
