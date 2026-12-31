// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA650;
extern void uiTextAreaWidgetSetColor_Metropolis(char *, int);

int uiTextAreaWidgetSetColorProperty_Metropolis(char *widget, int a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA650)) {
        uiTextAreaWidgetSetColor_Metropolis(widget, a);
        return 1;
    }
    return 0;
}
