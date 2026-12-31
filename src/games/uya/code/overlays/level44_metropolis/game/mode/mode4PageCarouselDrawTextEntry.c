// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D6D78

typedef struct { int asset, first, pad[2], align, y, rest[2], height, last; } Page;
extern Page D_00258C50[];
extern struct { char pad[34]; short page; char rest[868]; int font; } D_002588C0;
extern int D_00240480, D_001D6D78;
extern int mode4PageCarouselResolveEntryOffset_Metropolis(int, int *, int *);
extern char *mode4PageCarouselLookupAssetHandle_Metropolis(int);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, int);
extern void fontSetWindow_Metropolis(void *, int, int, int, int, int, int, int, int);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern void vaFontPrintWindowFunc_Metropolis(void *, int, char *, int, unsigned long, float, float);

void mode4PageCarouselDrawTextEntry_Metropolis(int entry, float alpha)
{
    char window[32];
    int page, offset, y;
    char *text;

    if (!mode4PageCarouselResolveEntryOffset_Metropolis(entry, &page, &offset))
        return;
    text = mode4PageCarouselLookupAssetHandle_Metropolis(D_00258C50[page].first + offset);
    if (!text)
        return;

    vaVU0_addGSRegister_Metropolis(71, 0x33001);
    {
        register int current __asm__("$2") = D_002588C0.page;
        y = D_00258C50[current].y + entry * D_00258C50[current].height;
        renderDrawSolidRect_Metropolis(y + 2, y + D_00258C50[D_002588C0.page].height - 2,
                                       0, D_00240480, (int)(alpha * 96.f) << 24);
    }

    fontSetWindow_Metropolis(window, y, y + D_00258C50[D_002588C0.page].height, 0,
                             D_00240480, D_00240480 / 2 + 2,
                             y + D_00258C50[D_002588C0.page].height / 2 + 1, D_002588C0.font, 3);
    vaFontPrintWindowFunc_Metropolis(
        window, vaColorLerpFunc_Metropolis(0, 0x80000000, alpha),
        text, -1, 0x80000000UL, 1.f, 1.f);

    fontSetWindow_Metropolis(window, y, y + D_00258C50[D_002588C0.page].height, 0,
                             D_00240480, D_00240480 / 2,
                             y + D_00258C50[D_002588C0.page].height / 2, D_002588C0.font, 3);
    vaFontPrintWindowFunc_Metropolis(
        window, vaColorLerpFunc_Metropolis(D_001D6D78 & 0xffffff, D_001D6D78, alpha),
        text, -1, 0x80000000UL, 1.f, 1.f);
}
