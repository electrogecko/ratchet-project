// shelf-compile-profile: g8_quadframe_branch_ps2eeas

typedef struct {
    short top, bottom, pad[2], x, y, width, height, gap, flags, spare[2], dx, dy;
} Window;
extern int func_120048(char *buffer, const char *fmt, ...);
extern const char D_245568[], D_245578[], D_245588[], D_2455C0[], D_2455F8[], D_245600[], D_245610[];
extern volatile int D_00240484;
extern void font1PrintWindow_Metropolis(int, int, int, int);
extern void vaFontPrintWindowFunc_Metropolis(float, float, int, int, int, int, unsigned long);
extern void func_00456808(int, int, int, int);
extern void renderDrawMessageBoxBorder_Metropolis(int top, int bottom, int left, int right, int alpha, int color);
extern void guiDrawHudBracketCorners_Metropolis(void *hud, float top, float bottom, float left, float right, unsigned int opacity, unsigned int rgb);

void guiRenderHudPromptTextLayout_Metropolis(void *hud, Window *w, int color, const char *text, int font, int center, int arg, int compact,
        const char *second, const char *third, unsigned char lines)
{
    char buf[512];
    int saved = w->flags;
    int x, y, left, right, top, bottom;

    /* The caller must keep the formatted prompt within 512 bytes. */
    w->flags |= 3;
    if (second) {
        if (third) {
            if (lines) {
                if (compact)
                    func_120048(buf, D_245568, text, 1, second, 1, third);
                else
                    func_120048(buf, D_245578, text, 1, 1, second, 1, third);
            } else {
                if (compact)
                    func_120048(buf, D_245588, text, 1, second, third);
                else
                    func_120048(buf, D_2455C0, text, 1, 1, second, third);
            }
        } else if (compact)
            func_120048(buf, D_2455F8, text, 1, second);
        else
            func_120048(buf, D_245600, text, 1, 1, second);
    } else
        func_120048(buf, D_245610, text);

    w->flags |= 4;
    switch (font) {
    case 0: font1PrintWindow_Metropolis((int)w, color, (int)buf, arg); break;
    case 1: vaFontPrintWindowFunc_Metropolis(1.0f, 1.0f, (int)w, color, (int)buf, arg, 0x80000000u); break;
    case 2: func_00456808((int)w, color, (int)buf, arg); break;
    }

    if (center) {
        w->top = (D_00240484 - w->height) >> 1;
        w->bottom = w->top + w->height;
        w->y = w->top + (w->height >> 1);
    }
    switch (font) {
    case 0: font1PrintWindow_Metropolis((int)w, color, (int)buf, arg); break;
    case 1: vaFontPrintWindowFunc_Metropolis(1.0f, 1.0f, (int)w, color, (int)buf, arg, 0x80000000u); break;
    case 2: func_00456808((int)w, color, (int)buf, arg); break;
    }

    x = (w->width >> 1) + 10;
    y = (w->height >> 1) + 5;
    w->flags &= ~4;
    {
        int cx = w->x;
        int cy = w->y;
        top = cy - y;
        left = cx - x;
        right = cx + x;
        bottom = cy + y;
    }
    renderDrawMessageBoxBorder_Metropolis(top, bottom, left, right, 96, 0x600e5092);
    guiDrawHudBracketCorners_Metropolis(hud, top, bottom, left, right, 96, 0x332299de);

    w->dx = 2;
    w->dy = 2;
    w->flags |= 0x20;
    switch (font) {
    case 0: font1PrintWindow_Metropolis((int)w, color, (int)buf, arg); break;
    case 1: vaFontPrintWindowFunc_Metropolis(1.0f, 1.0f, (int)w, color, (int)buf, arg, 0x80000000u); break;
    case 2: func_00456808((int)w, color, (int)buf, arg); break;
    }
    w->flags = saved;
}
