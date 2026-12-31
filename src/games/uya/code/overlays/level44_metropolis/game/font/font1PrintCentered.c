// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void vaFontSet_Metropolis(int);
extern void vaFontPrintFunc_Metropolis(float, float, float, float, int, const void *, int, int, int, unsigned long, float, float);
extern int vaGetTextWidthFunc_Metropolis(const void *, int, float);
extern int D_001D5D60;

int font1PrintCentered_Metropolis(int x, int y, int color, const void *text, int length)
{
    int old = D_001D5D60;
    vaFontSet_Metropolis(1);
    vaFontPrintFunc_Metropolis(x, y, 1.0f, 1.0f, color, text, length, 1, 0, 0x80000000u, 0.0f, 0.0f);
    x -= vaGetTextWidthFunc_Metropolis(text, length, 1.0f) >> 1;
    vaFontSet_Metropolis(old);
    return x;
}
