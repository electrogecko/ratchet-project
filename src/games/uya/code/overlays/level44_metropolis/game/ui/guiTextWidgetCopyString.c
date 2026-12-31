// shelf-compile-profile: g16_opt_stack_fpu1_divla_ps2eeas_g0

extern int *D_002412A0;
extern float D_2412C0[4], D_2412D0[4];
extern char *func_120D28(char *dst, const char *src, int size);
extern void guiTextBracketWidgetSetMultilineText_Metropolis(unsigned char *widget, float x, float y, int font, int arg);

void guiTextWidgetCopyString_Metropolis(unsigned char *ui, int index, const char *text, int duration)
{
    register int timer __asm__("$16") = 180;
    int font;
    float x = 255.0f;
    float y = 135.0f;
    int count;
    int offset;

    if (duration != -1)
        timer = duration;
    func_120D28((char *)ui + index * 560 + 18024, text, 254);

    font = 1;
    count = *D_002412A0;
    if (count >= 2) {
        x = (int)(x / D_2412C0[0] * D_2412C0[count - 1]);
        y = (int)(y / D_2412D0[0] * D_2412D0[count - 1]);
        font = 0;
    }

    /* Retail recomputes the widget offset before moving the scaled coordinates. */
    __asm__ ("" : "+r"(index), "+f"(x));
    offset = index * 560;
    __asm__ ("" : "+f"(x), "+f"(y), "+r"(timer) : "r"(offset));
    guiTextBracketWidgetSetMultilineText_Metropolis(ui + 17888 + offset, x, y, font, timer);
}
