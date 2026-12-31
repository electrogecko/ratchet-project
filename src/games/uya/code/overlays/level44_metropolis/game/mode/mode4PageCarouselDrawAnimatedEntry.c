// shelf-compile-profile: g8_opt_stack_fpu2_addsrc_ps2eeas_g8
// shelf-hoist-only: D_001D6D78 D_001D6D7C

typedef struct { int asset, first, pad[2], align, y, mode, count, height, duration; } Page;
extern Page D_00258C50[];
extern struct { char pad[34]; short page; char rest[856]; float fade; int steps; float spacing; } D_002588C0;
extern int D_001D6D78;
extern float D_001D6D7C;
extern int mode4PageCarouselResolveEntryOffset_Metropolis(int, int *, int *);
extern char *mode4PageCarouselLookupAssetHandle_Metropolis(int);
extern void mode4PageCarouselResolveTextX_Metropolis(char *, float, int, int, int, int);

void mode4PageCarouselDrawAnimatedEntry_Metropolis(int entry, float t)
{
    int page, offset, y, i;
    char *text;
    float blend;

    if (!mode4PageCarouselResolveEntryOffset_Metropolis(entry, &page, &offset))
        return;
    text = mode4PageCarouselLookupAssetHandle_Metropolis(D_00258C50[page].first + offset);
    if (!text)
        return;

    y = D_00258C50[D_002588C0.page].y + entry * D_00258C50[D_002588C0.page].height;
    if (t > 1.f - D_002588C0.fade) {
        blend = (t - 1.f + D_002588C0.fade) / D_002588C0.fade;
        if (blend > 1.f)
            blend = 1.f;
        else if (blend < 0.f)
            blend = 0.f;
        mode4PageCarouselResolveTextX_Metropolis(text, blend, 3, D_001D6D78, y, 1);

        for (i = D_002588C0.steps; i >= 0; i--) {
            float blend = (t - 1.f + D_002588C0.fade) / D_002588C0.fade + i * D_002588C0.spacing;
            register float ratio __asm__("$f4") = (float)(D_002588C0.steps - i) / D_002588C0.steps;
            int shade = (int)(D_001D6D7C * ratio);
            int color = 0x80000000 | (shade << 16) | (shade << 8) | shade;
            if (blend > 1.f)
                blend = 1.f;
            else if (blend < 0.f)
                blend = 0.f;
            mode4PageCarouselResolveTextX_Metropolis(text, blend, 3, color, y, 0);
        }
    } else if (t < D_002588C0.fade) {
        blend = t / D_002588C0.fade;
        if (blend > 1.f)
            blend = 1.f;
        else if (blend < 0.f)
            blend = 0.f;
        mode4PageCarouselResolveTextX_Metropolis(text, blend, 2, D_001D6D78, y, 1);

        for (i = D_002588C0.steps; i >= 0; i--) {
            float blend = t / D_002588C0.fade - i * D_002588C0.spacing;
            register float ratio __asm__("$f4") = (float)(D_002588C0.steps - i) / D_002588C0.steps;
            int shade = (int)(D_001D6D7C * ratio);
            int color = 0x80000000 | (shade << 16) | (shade << 8) | shade;
            if (blend > 1.f)
                blend = 1.f;
            else if (blend < 0.f)
                blend = 0.f;
            mode4PageCarouselResolveTextX_Metropolis(text, blend, 2, color, y, 0);
        }
    } else {
        mode4PageCarouselResolveTextX_Metropolis(text, 1.f, 0, D_001D6D78, y, 1);
        mode4PageCarouselResolveTextX_Metropolis(text, -2.2f, 1, 0x80000000, y - 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(text, 0.f, 1, 0x80000000, y - 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(text, 2.2f, 1, 0x80000000, y - 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(text, -2.2f, 1, 0x80000000, y + 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(text, 0.f, 1, 0x80000000, y + 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(text, 2.2f, 1, 0x80000000, y + 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(text, 1.f, 0, D_001D6D78, y, 0);
    }
}
