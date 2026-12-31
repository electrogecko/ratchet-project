// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern float fontComputeFitScale_Metropolis(char *, int, int);
extern void vaFontPrintFunc_Metropolis(float, float, float, float, int, char *, int, int, int, float, float, unsigned long);

void fontPrintCenteredFitWidth_Metropolis(int x, int y, int color, char *str, int len, int maxW)
{
    float scale = fontComputeFitScale_Metropolis(str, len, maxW);
    vaFontPrintFunc_Metropolis((float)x, (float)y, scale, scale, color, str, len, 1, 0, 0.0f, 0.0f, 0x80000000UL);
}
