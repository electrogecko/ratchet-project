// shelf-compile-profile: g8_opt_stack_ps2eeas

extern void vaFontPrintFunc_Metropolis(float x, float y, float scaleX, float scaleY,
                                      int color, const char *text, int width, int a, int b,
                                      unsigned long flags, float offsetX, float offsetY);

void func_004566F0(float x, float y, float scale, int color,
                   const char *text, int width, int texture, int font)
{
    (void)texture;
    (void)font;
    vaFontPrintFunc_Metropolis(x, y, scale, scale, color, text, width,
                               0, 0, 0x80000000ul, 0.0f, 0.0f);
}
