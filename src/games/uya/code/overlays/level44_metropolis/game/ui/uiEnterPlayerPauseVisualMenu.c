typedef struct {
    int capacity;
    char *cells;
    int flags, rows, visible, columns;
    float scale, y, step;
    float x[4], widths[4], extra[4];
} MenuConfig;

extern int *D_002412A0;
extern int D_001D835C;
extern float D_001D8378, D_001D8370, D_001D837C, D_001D8380, D_001D8384, D_001D8374;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern char *uiGetPlayerPauseMenuScratch_Metropolis(int);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern int uiConfigurePreloadedImageMenuSource_Metropolis(void *, MenuConfig *);
extern void uiSetPreloadedImageMenuHighlightLayout_Metropolis(void *, int,
    float, float, float, float, float);
extern void uiSetPreloadedImageMenuRootLayout_Metropolis(void *, float, float, float, float);
extern void uiSetPreloadedImageMenuScrollTickLayout_Metropolis(void *, int, float, float, float);
extern void uiAlignPreloadedImageMenuColumns_Metropolis(void *, int, int, int);
extern void uiPatchPlayerPauseVisualOptionLabels_Metropolis(void);
extern void *func_11D534(void *, int, int);
extern void vaFontSet_Metropolis(int);
extern void uiFitPreloadedImageMenuColumns_Metropolis(int, int, float *, float *, float);
extern void uiSetPreloadedImageMenuCellScale_Metropolis(void *, int, int, float, float);
extern void uiSetPreloadedImageMenuColumnVisible_Metropolis(void *, int, int);

void uiEnterPlayerPauseVisualMenu_Metropolis(void)
{
    MenuConfig config;
    int slot = 0;
    int group = uiGetActiveGroupIndex_Metropolis();
    register float x __asm__("$f21") = .5f;
    register float y __asm__("$f23") = .5f;
    register float size __asm__("$f22") = 10.439128f;

    switch (group) {
    case 1: slot = 1; break;
    case 2: slot = 2; break;
    case 3: slot = 3; break;
    case 0: default: break;
    }
    if (*D_002412A0 >= 3) {
        y = 0.f;
        size = 10.f;
        switch (group) {
        case 0: case 2: x = .5f; break;
        case 1: case 3: x = 1.5f; break;
        }
    } else if (*D_002412A0 >= 2) {
        y = 0.f;
        size = 10.f;
        switch (group) {
        case 0: x = .5f; break;
        case 1: x = 1.f; break;
        }
    }

    D_001D835C = 4;
    D_001D8378 = .139494f;
    D_001D8370 = .290759f;

    config.capacity = 512;
    config.cells = uiGetPlayerPauseMenuScratch_Metropolis(group);
    {
        register int cols __asm__("$7") = 2;
        register int count __asm__("$5") = D_001D835C;
        register int visible __asm__("$6") = count < 9 ? count : 8;
        config.visible = visible;
        config.columns = cols;
        config.rows = count;
    }
    config.scale = 1.f;
    config.y = D_001D8370;
    config.step = D_001D8378;
    config.flags = 20;
    config.x[0] = D_001D837C;
    config.x[1] = D_001D8380;
    config.x[2] = 1.f;
    config.x[3] = 1.f;
    config.widths[0] = D_001D8384;
    config.widths[1] = D_001D8380 - D_001D837C - D_001D8384;
    config.widths[2] = 0.f;
    config.widths[3] = 0.f;
    config.extra[0] = 0.f;
    config.extra[1] = 0.f;
    config.extra[2] = 0.f;
    config.extra[3] = 0.f;

    uiConfigurePreloadedImageMenuSource_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), &config);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, x,
        ({ register float h __asm__("$f13") = .817342f; h; }),
        .045f, .0425f, .35f);
    uiSetPreloadedImageMenuRootLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), x, y,
        ({ register float w __asm__("$f14") = .817342f; w; }), size);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, D_001D8374, .00666f, .03f);
    uiAlignPreloadedImageMenuColumns_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1, 3);
    uiAlignPreloadedImageMenuColumns_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2, 3);
    uiPatchPlayerPauseVisualOptionLabels_Metropolis();

    if (*D_002412A0 >= 2) {
        float widths[2];
        float scale = 1.f;
        float sy;
        register int imageSlot __asm__("$4");
        int i, j;

        func_11D534(widths, 0, 8);
        vaFontSet_Metropolis(1);
        uiFitPreloadedImageMenuColumns_Metropolis(
            config.visible, config.columns, &scale, widths, D_001D8380 - D_001D837C);
        if (scale > 1.f)
            scale = 1.f;

        /* Keep the image slot live across both column width loads. */
        imageSlot = slot;
        __asm__("" : "+r"(imageSlot));
        sy = scale;
        config.scale = scale;
        config.widths[0] = ({ register float first __asm__("$f0") = widths[0]; first; });
        config.widths[1] = widths[1];

        uiConfigurePreloadedImageMenuSource_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(imageSlot), &config);
        uiSetPreloadedImageMenuHighlightLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, .5f,
            ({ register float h __asm__("$f13") = .817342f; h; }),
            .09f, .0425f, .35f);
        uiSetPreloadedImageMenuRootLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), x, y,
            ({ register float w __asm__("$f14") = .817342f; w; }), size);
        uiSetPreloadedImageMenuScrollTickLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, D_001D8374, .00666f, .03f);
        uiAlignPreloadedImageMenuColumns_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1, 3);
        uiAlignPreloadedImageMenuColumns_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2, 3);

        if (*D_002412A0 >= 2)
            sy *= 2.f;
        for (i = 0; i < config.visible; i++)
            for (j = 0; j < config.columns; j++)
                uiSetPreloadedImageMenuCellScale_Metropolis(
                    vaGetPreLoadedImageBufferSource_Metropolis(slot), j, i + 1, scale, sy);
        uiPatchPlayerPauseVisualOptionLabels_Metropolis();
    }

    uiSetPreloadedImageMenuColumnVisible_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 1);
}
