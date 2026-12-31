// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void vaFontPrintFunc_Metropolis(float, float, float, float, int, const void *, int, int, int, unsigned long, float, float);

void fontPrintScaled_Metropolis(float x, float y, float scale, int color, const void *text, int length)
{
    vaFontPrintFunc_Metropolis(x, y, scale, scale, color, text, length, 0, 0, 0x80000000u, 0.0f, 0.0f);
}
