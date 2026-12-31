// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA650;
extern void uiWidgetGetBasePosition_Metropolis(char *, float *, float *);

int uiTextAreaWidgetGetPositionProperty_Metropolis(char *widget, float *a, float *b)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA650)) {
        uiWidgetGetBasePosition_Metropolis(widget, a, b);
        return 1;
    }
    return 0;
}
