// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_1A5990[];
extern int soundPlayGlobalDefinition_Metropolis(int, int, int);
extern void D_00193D50(int);

void uiTogglePauseVisualWidescreen_Metropolis(int buttons)
{
    if (buttons & 0xA040)
    {
        int s = soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        int v = !D_1A5990[2];
        D_1A5990[2] = v;
        D_00193D50(!v);
        (void)s;
    }
}
