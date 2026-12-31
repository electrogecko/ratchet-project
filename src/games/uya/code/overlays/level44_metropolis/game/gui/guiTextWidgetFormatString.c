// shelf-compile-profile: g16_opt_stack_framesaves_divindex_ps2eeas_g8

typedef struct { char pad[136]; char text[424]; } Widget;
typedef struct { char pad[17888]; Widget widgets[0]; } Panel;
extern int *D_002412A0;
extern float D_002412C0[4], D_002412D0[4];
extern char *vaUiMsgStringFunc_Metropolis(int);
extern int func_120048(char *, const char *, ...);
extern void guiTextBracketWidgetSetText_Metropolis(Widget *, int, float, float, int);

void guiTextWidgetFormatString_Metropolis(Panel *panel, int idx, int id, int value, int ticks)
{
    register int index __asm__("$19") = idx;
    register int single __asm__("$20") = 1;
    float width = 255.0f, height = 135.0f;
    register int count __asm__("$3");

    if (ticks == -1)
        ticks = 120;
    func_120048((char *)panel + index * sizeof(Widget) + 18024,
        vaUiMsgStringFunc_Metropolis(id), value);

    __asm__ volatile ("" : "+r"(index) : : "memory");
    {
        register int *views __asm__("$3") = D_002412A0;
        count = *views;
    }
    if (count > 1) {
        width = (int)((width / D_002412C0[0]) * D_002412C0[count - 1]);
        height = (int)((height / D_002412D0[0]) * D_002412D0[count - 1]);
        single = 0;
    }

    guiTextBracketWidgetSetText_Metropolis(&panel->widgets[index], single, width, height, ticks);
}
