typedef struct { int asset, first, pad[2], align, y, rest[2], height, last; } Page;
extern Page D_00258C50[];
extern struct { char pad[34]; short page; char rest[852]; float start; char unused[12]; int font; } D_002588C0;
extern int D_00240480;
extern int func_120884(char *);
extern int fontGetTextWidthUnitScale_Metropolis(char *, int);
extern int mode4PageCarouselInterpolateTextX_Metropolis(float, float, float);
extern void fontSetWindow_Metropolis(void *, int, int, int, int, int, int, int, int);
extern void vaFontPrintWindowFunc_Metropolis(void *, int, char *, int, unsigned long, float, float);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, long);

void mode4PageCarouselResolveTextX_Metropolis(char *text, float t, int mode, int color, int y, int pass)
{
    char window[32];
    int x = 0;
    float alpha = 0.f;
    int width = fontGetTextWidthUnitScale_Metropolis(text, func_120884(text));

    switch (mode) {
    case 1:
        x = (int)t;
        /* Fall through to add the screen center. */
    case 0:
        alpha = 1.f;
        x += D_00240480 / 2;
        break;
    case 2:
        x = mode4PageCarouselInterpolateTextX_Metropolis(
            D_002588C0.start, D_00240480 / 2 + (float)width, t) - width;
        alpha = t;
        break;
    case 3:
        x = width + D_00240480 - mode4PageCarouselInterpolateTextX_Metropolis(
            D_002588C0.start, D_00240480 / 2 + (float)width, 1.f - t);
        alpha = 1.f - t;
        break;
    }

    if (pass == 0) {
        fontSetWindow_Metropolis(window, y, y + D_00258C50[D_002588C0.page].height,
                                 -D_00240480, D_00240480 * 2, x,
                                 y + D_00258C50[D_002588C0.page].height / 2, D_002588C0.font, 3);
        vaFontPrintWindowFunc_Metropolis(window, color, text, -1, 0x80000000UL, 1.f, 1.f);
    } else if (pass == 1) {
        int shade = (int)(alpha * 96.f);
        renderDrawSolidRect_Metropolis(y + 2, y + D_00258C50[D_002588C0.page].height - 2,
                                       -D_00240480, D_00240480 * 2, shade << 24);
    }
}
