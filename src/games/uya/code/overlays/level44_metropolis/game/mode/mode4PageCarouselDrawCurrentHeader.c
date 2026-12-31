typedef struct { int asset, first, pad[2], align, y, rest[2], height, last; } Page;
extern Page D_00258C50[];
extern struct { char pad[34]; short page; char rest[868]; int font; } D_002588C0;
extern int D_00240480, D_001D6D78;
extern char *mode4PageCarouselLookupAssetHandle_Metropolis(int);
extern void fontSetWindow_Metropolis(void *, int, int, int, int, int, int, int, int);
extern void vaFontPrintWindowFunc_Metropolis(void *, int, char *, int, unsigned long, float, float);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, int);

void mode4PageCarouselDrawCurrentHeader_Metropolis(void)
{
    char window[32];
    char *title = mode4PageCarouselLookupAssetHandle_Metropolis(D_00258C50[D_002588C0.page].asset);
    int i, top, height;

    if (title) {
        fontSetWindow_Metropolis(window, 0, D_00258C50[D_002588C0.page].y, 0,
                                 D_00240480, D_00240480 / 2,
                                 D_00258C50[D_002588C0.page].align, 18, 1);
        vaFontPrintWindowFunc_Metropolis(window, D_001D6D78, title, -1, 0x80000000UL, 1.f, 1.f);

        top = D_00258C50[D_002588C0.page].y - 2;
        height = D_00258C50[D_002588C0.page].y - 4;
        for (i = 0; i < 6; i++) {
            renderDrawSolidRect_Metropolis(top - height, top, -D_00240480, D_00240480 * 2, 0x18000000);
            height = height * 5 / 6;
        }
        fontSetWindow_Metropolis(window, 0, D_00258C50[D_002588C0.page].y, 0,
                                 D_00240480, D_00240480 / 2,
                                 D_00258C50[D_002588C0.page].align, 18, 1);
        vaFontPrintWindowFunc_Metropolis(window, D_001D6D78, title, -1, 0x80000000UL, 1.f, 1.f);
    }
}
