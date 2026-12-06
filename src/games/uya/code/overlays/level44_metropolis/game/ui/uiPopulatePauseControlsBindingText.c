/* shelf-compile-profile: opt_stack */
typedef struct {
    int sel;
    int unused4;
    int maxIndex;
} UiPauseControlsOption_Metropolis;

extern int uiGetActiveGroupIndex_Metropolis(void);
extern int vaWidgetSetText_Metropolis(int widgetId, const char *text);
extern UiPauseControlsOption_Metropolis D_003B7C98[6][4];
extern const char *D_002B3148[12][3];

void uiPopulatePauseControlsBindingText_Metropolis(void)
{
    int group = uiGetActiveGroupIndex_Metropolis();
    UiPauseControlsOption_Metropolis *opt = &D_003B7C98[0][group];

    vaWidgetSetText_Metropolis(0x54000A, D_002B3148[0][opt->sel]);
    vaWidgetSetText_Metropolis(0x54000E, D_002B3148[1][opt->sel]);
    vaWidgetSetText_Metropolis(0x540012, D_002B3148[2][opt->sel]);
    vaWidgetSetText_Metropolis(0x540016, D_002B3148[3][opt->sel]);
    vaWidgetSetText_Metropolis(0x54001A, D_002B3148[4][opt->sel]);
    vaWidgetSetText_Metropolis(0x54001E, D_002B3148[5][opt->sel]);
    vaWidgetSetText_Metropolis(0x540022, D_002B3148[10][opt->sel]);
    vaWidgetSetText_Metropolis(0x540026, D_002B3148[11][opt->sel]);
    vaWidgetSetText_Metropolis(0x54002A, D_002B3148[8][opt->sel]);
    vaWidgetSetText_Metropolis(0x54002E, D_002B3148[7][opt->sel]);
    vaWidgetSetText_Metropolis(0x540032, D_002B3148[6][opt->sel]);
    vaWidgetSetText_Metropolis(0x540036, D_002B3148[9][opt->sel]);
}
