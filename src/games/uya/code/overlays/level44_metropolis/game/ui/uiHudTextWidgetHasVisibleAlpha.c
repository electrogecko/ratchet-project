// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern char *D_00242BD0;
extern int guiTextWidgetHasVisibleAlpha_Metropolis(char *, int);

int uiHudTextWidgetHasVisibleAlpha_Metropolis(int id)
{
    if (D_00242BD0) return guiTextWidgetHasVisibleAlpha_Metropolis(D_00242BD0 + 0x1fca8, id);
    return 0;
}
