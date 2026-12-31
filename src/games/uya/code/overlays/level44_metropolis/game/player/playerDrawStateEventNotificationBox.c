// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { int words[8]; } Window;
extern int *D_002412A0;
extern int D_00240480, D_00240484, D_002415F0;
extern char *vaUiMsgStringFunc_Metropolis(int);
extern void vaFontSet_Metropolis(int);
extern void renderDrawMessageBoxBorder_Metropolis(int, int, int, int, int, int);
extern void uiDrawHudBracketCorners_Metropolis(float, float, float, float, int, int);
extern void fontSetWindow_Metropolis(Window *, int, int, int, int, int, int, int, int);
extern void vaFontPrintWindowFunc_Metropolis(Window *, long, char *, int, unsigned long, float, float);

void playerDrawStateEventNotificationBox_Metropolis(void)
{
    Window window;
    float scale, width, height;
    int size, offset, x, y, dx, dy, left, right, top, bottom;
    char *text;
    int font;

    if (*D_002412A0 > 1) {
        size = 14;
        x = D_00240480 * 0.47f;
        y = D_00240484 * 0.81f;
        offset = 1;
        scale = 0.85f;
        width = 0.255f;
        height = 0.14f;
    } else {
        size = 16;
        x = D_00240480 * 0.465f;
        y = D_00240484 * 0.825f;
        offset = 2;
        scale = 1.f;
        width = 0.25f;
        height = 0.09f;
    }

    dy = height * D_00240484;
    dx = width * D_00240480;
    left = x - dx;
    right = x + dx;
    top = y - dy;
    bottom = y + dy;

    text = vaUiMsgStringFunc_Metropolis(4736);
    font = D_002415F0;
    vaFontSet_Metropolis(1);
    renderDrawMessageBoxBorder_Metropolis(top, bottom, left, right, 80, 0x500e5092);
    uiDrawHudBracketCorners_Metropolis(top, bottom, left, right, 51, 0x332299de);

    /* Draw the offset shadow first. */
    fontSetWindow_Metropolis(&window, top + offset, bottom + offset,
        left + offset, right + offset, x + offset, y + offset, size, 3);
    vaFontPrintWindowFunc_Metropolis(&window, (int)0x80000000, text, -1,
        0x80000000UL, scale, scale);

    fontSetWindow_Metropolis(&window, top, bottom, left, right, x, y, size, 3);
    vaFontPrintWindowFunc_Metropolis(&window, (int)0x8066ccff, text, -1,
        0x80000000UL, scale, scale);
    vaFontSet_Metropolis(font);
}
