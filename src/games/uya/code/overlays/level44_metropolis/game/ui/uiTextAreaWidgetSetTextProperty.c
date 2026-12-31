// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA650;
extern void uiTextAreaWidgetSetText_Metropolis(char *, const void *);

int uiTextAreaWidgetSetTextProperty_Metropolis(char *widget, const void *a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA650)) {
        uiTextAreaWidgetSetText_Metropolis(widget, a);
        return 1;
    }
    return 0;
}
