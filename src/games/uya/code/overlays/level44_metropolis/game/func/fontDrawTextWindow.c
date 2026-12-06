/* shelf-compile-profile: g8_opt_stack */

extern void vaFontSet_Metropolis(int font);
extern void fontInitTextWindow_Metropolis(void *window, int y0, int y1, int x0, int x1, int x, int y, int flags, int a8);
extern void vaFontPrintWindowFunc_Metropolis(void *window, unsigned int colour, const void *record, int handle, unsigned long mode, float sx, float sy);
extern int D_001D5D60;

int func_00456210(int x, int y, int w, int h, unsigned int colour, const void *record, int handle)
{
    unsigned char window[32];
    int savedFont = D_001D5D60;

    vaFontSet_Metropolis(1);
    fontInitTextWindow_Metropolis(window, y, y + h, x, x + w, x, y, 16, 0);
    vaFontPrintWindowFunc_Metropolis(window, colour, record, handle, 0x80000000UL, 1.0f, 1.0f);
    vaFontSet_Metropolis(savedFont);

    return *(short *)(window + 14);
}
