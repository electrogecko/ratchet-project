// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void vaFontPrintFunc_Metropolis(float, float, float, float, int, const void *, int, int, int, unsigned long, float, float);
extern int vaGetTextWidthFunc_Metropolis(const void *, int, float);

int vaFontPrintCenterFunc_Metropolis(int x, int y, int color, const void *text, int length)
{
    vaFontPrintFunc_Metropolis(x, y, 1.0f, 1.0f, color, text, length, 1, 0, 0x80000000u, 0.0f, 0.0f);
    return x - (vaGetTextWidthFunc_Metropolis(text, length, 1.0f) >> 1);
}
