// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA650;
extern void uiTextAreaWidgetSetMessageRange_Metropolis(char *, int, short, short, int);

int uiTextAreaWidgetSetMessageProperty_Metropolis(char *widget, int a, short b, short c, int d)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA650)) {
        uiTextAreaWidgetSetMessageRange_Metropolis(widget, a, b, c, d);
        return 1;
    }
    return 0;
}
