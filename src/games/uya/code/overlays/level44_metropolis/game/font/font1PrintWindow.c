// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void vaFontSet_Metropolis(int);
extern void vaFontPrintWindowFunc_Metropolis(float, float, int, int, int, int, unsigned long);
extern int D_001D5D60;

void font1PrintWindow_Metropolis(int a0, int a1, int a2, int a3)
{
    int old = D_001D5D60;
    vaFontSet_Metropolis(1);
    vaFontPrintWindowFunc_Metropolis(1.0f, 1.0f, a0, a1, a2, a3, 0x80000000u);
    vaFontSet_Metropolis(old);
}
