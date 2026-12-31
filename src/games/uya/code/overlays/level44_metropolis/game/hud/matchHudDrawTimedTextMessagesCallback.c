// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int D_00248398, D_00249620, D_0034F2E0[];
extern char D_0034F4F8[][48];
extern int func_120884(const char *);
extern void vaFontPrintFunc_Metropolis(float, float, unsigned long, float, float, const char *, int, int, int, unsigned long, float, float);

int matchHudDrawTimedTextMessagesCallback_Metropolis(void)
{
    int i;

    if (D_00248398)
        return 0;

    for (i = 0; i < D_00249620; ++i) {
        float y = 390 - (D_0034F2E0[106] + i) * 15;
        char *text = D_0034F4F8[i];
        int length = func_120884(text);
        vaFontPrintFunc_Metropolis(15.0f, y, 0xb080ffffUL, 1.0f, 1.0f, text, length, 0, 0, 0x80000000UL, 0.0f, 0.0f);
    }

    return 0;
}
