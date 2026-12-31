// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

#include "metropolis_text_bracket.h"

extern int font1GetTextWidthUnitScale_Metropolis(const void *text, int length);
extern int fontGetTextWidthUnitScale_Metropolis(const void *text, int length);
extern int fontGetTextWidthScaled_Metropolis(float scale, const void *text, int length);
extern int *D_002412A0;
extern float D_2412D0[4];

extern void *func_11D534(void *dst, int fill, int size);

void guiTextBracketWidgetSetMultilineText_Metropolis(TextBracketWidget *w, float x, float y, int font, int timer)
{
    unsigned char line[256];
    int length = 0, width = 1, single = 1, i = 0;
    int n;

    w->position[0] = x;
    w->position[1] = y;
    w->timer = timer;
    w->font = font;
    w->text[255] = 0;
    w->lines = 1;
    w->width = 0;
    func_11D534(line, 0, 256);
    func_11D534(w->starts, 0, 120);
    w->starts[w->lines - 1] = w->text;

    /* Retail splits in place. At most 29 separators fit in starts. */
    while (i < 255 && w->text[i]) {
        int c = w->text[i];
        if ((unsigned char)c == 1) {
            single = 0;
            line[length] = 0;
            w->text[i] = 0;
            w->starts[w->lines] = &w->text[i + 1];
            w->lines++;
            switch (w->font) {
            case 0:
                width = font1GetTextWidthUnitScale_Metropolis(line, -1);
                break;
            case 1:
                n = *D_002412A0;
                if (n > 1)
                    width = fontGetTextWidthScaled_Metropolis(
                        D_2412D0[n - 1] / D_2412D0[0], line, -1);
                else
                    width = fontGetTextWidthUnitScale_Metropolis(line, -1);
                break;
            case 2:
                break;
            }
            w->width = w->width < width ? width : w->width;
            length = 0;
        } else {
            line[length++] = c;
        }
        i++;
    }

    /* The final line uses the existing scratch terminator. A shorter
       tail can retain bytes from the previous line when measured. */
    if (single) {
        switch (w->font) {
        case 0:
            w->width = font1GetTextWidthUnitScale_Metropolis(line, -1);
            break;
        case 1:
            n = *D_002412A0;
            if (n > 1)
                w->width = fontGetTextWidthScaled_Metropolis(
                    D_2412D0[n - 1] / D_2412D0[0], line, -1);
            else
                w->width = fontGetTextWidthUnitScale_Metropolis(line, -1);
            break;
        case 2:
            break;
        }
    } else {
        switch (w->font) {
        case 0:
            width = font1GetTextWidthUnitScale_Metropolis(line, -1);
            break;
        case 1:
            n = *D_002412A0;
            if (n > 1)
                width = fontGetTextWidthScaled_Metropolis(
                    D_2412D0[n - 1] / D_2412D0[0], line, -1);
            else
                width = fontGetTextWidthUnitScale_Metropolis(line, -1);
            break;
        case 2:
            break;
        }
        w->width = w->width < width ? width : w->width;
    }
    *w->visible = 1.0f;
}
