// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void vaFontPrintWindowFunc_Metropolis(unsigned, const void *, int, int, unsigned long, float, float);

void func_00456808(unsigned color, const void *text, int length, int align)
{
    vaFontPrintWindowFunc_Metropolis(color, text, length, align, 0x80000000u, 1.0f, 1.0f);
}
