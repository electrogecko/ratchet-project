// shelf-compile-profile: g8_opt_stack_bindingformats_ps2eeas_g8
// shelf-hoist-only: D_001D8578 D_001D8574 D_001D857C D_001D8580 D_001D8584

typedef struct { // 0x54
    /* 0x00 */ int capacity;
    /* 0x04 */ char *cells;
    /* 0x08 */ int flags;
    /* 0x0c */ int rows;
    /* 0x10 */ int visible;
    /* 0x14 */ int columns;
    /* 0x18 */ float scale;
    /* 0x1c */ float y;
    /* 0x20 */ float step;
    /* 0x24 */ float x[4];
    /* 0x34 */ float widths[4];
    /* 0x44 */ float extra[4];
} MenuConfig;
extern int *D_002412A0;
extern float D_001D8578, D_001D8574, D_001D857C, D_001D8580, D_001D8584;
extern char D_00243EB0[], D_00243EB8[], D_00243EC0[];
extern char *D_002B3100[];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern char *uiGetPlayerPauseMenuScratch_Metropolis(int);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern int uiConfigurePreloadedImageMenuSource_Metropolis(void *, MenuConfig *);
extern void uiSetPreloadedImageMenuHighlightLayout_Metropolis(void *, int, float, float, float, float, float);
extern void uiSetPreloadedImageMenuScrollTickLayout_Metropolis(void *, int, float, float, float);
extern void uiSetPreloadedImageMenuRootLayout_Metropolis(void *, float, float, float, float);
extern void uiAlignPreloadedImageMenuColumns_Metropolis(void *, int, int, int);
extern void uiSetPreloadedImageMenuColumnVisible_Metropolis(void *, int, int);
extern char *uiGetPreloadedImageMenuCellString_Metropolis(void *, int, int);
extern char *vaUiMsgStringFunc_Metropolis(int);
extern int func_120048(char *, char *, ...);
extern void *func_11D534(void *, int, int);
extern void vaFontSet_Metropolis(int);
extern int vaGetTextWidthFunc_Metropolis(char *, int, float);
extern void uiFitPreloadedImageMenuColumns_Metropolis(int, int, float *, float *, float);
extern void uiSetPreloadedImageMenuCellScale_Metropolis(void *, int, int, float, float);
void uiRenderPauseControlsBindingRows_Metropolis(void)
{
    MenuConfig config;
    int slot = 0;
    int group;
    float x, y, size;
    register char *cell __asm__("$16");
    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: break;
    case 1: slot = 1; break;
    case 2: slot = 2; break;
    case 3: slot = 3; break;
    }
    group = uiGetActiveGroupIndex_Metropolis();
    x = .5f;
    y = .5f;
    size = .72764f;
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
    D_001D8578 = .139494f;
    D_001D8574 = .221012f;
    config.capacity = 512;
    config.cells = uiGetPlayerPauseMenuScratch_Metropolis(group);
    config.flags = 20;
    config.rows = 5;
    config.visible = 5;
    config.columns = 2;
    config.scale = 1.f;
    config.y = D_001D8574;
    config.step = D_001D8578;
    config.x[0] = D_001D857C;
    config.x[1] = D_001D8580;
    config.x[2] = 1.f;
    config.x[3] = 1.f;
    config.widths[0] = D_001D8584;
    config.widths[1] = D_001D8580 - D_001D857C - D_001D8584;
    config.widths[2] = 0.f;
    config.widths[3] = 0.f;
    config.extra[0] = 0.f;
    config.extra[1] = 0.f;
    config.extra[2] = 0.f;
    config.extra[3] = 0.f;

    uiConfigurePreloadedImageMenuSource_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), &config);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0,
        ({ register float xx __asm__("$f12") = x; xx; }),
        ({ register float h __asm__("$f13") = .815506f; h; }), .045f, .0425f, .35f);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, .023f, .00666f, .03f);
    uiSetPreloadedImageMenuRootLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), x, y,
        ({ register float w __asm__("$f14") = .815506f; w; }), size);
    uiAlignPreloadedImageMenuColumns_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1, 3);
    uiAlignPreloadedImageMenuColumns_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2, 3);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 1);

    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 0);
    func_120048(cell, D_00243EB0,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(5603); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1);
    func_120048(cell, D_00243EB8,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(401); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 2);
    func_120048(cell, D_00243EB8,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(400); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 3);
    func_120048(cell, D_00243EB8,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(572); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 4);
    {
        char *label = vaUiMsgStringFunc_Metropolis(399);
        register char *fmt __asm__("$5") = D_00243EB8;
        char *msg = label;
        __asm__("" : "+r"(fmt), "+r"(cell));
        func_120048(cell, fmt, msg);
    }

    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 0);
    func_120048(cell, D_00243EB0,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(4953); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 1);
    func_120048(cell, D_00243EB0,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(402); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2);
    func_120048(cell, D_00243EB0,
        ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(402); msg; }));
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 3);
    func_120048(cell, D_00243EC0);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 4);
    func_120048(cell, D_00243EB0, vaUiMsgStringFunc_Metropolis(374));
    if (*D_002412A0 >= 2) {
        float widths[2];
        float scale = 1.f;
        float sy;
        int i, maxWidth = 0;
        /* Fit split-screen columns using the widest binding label. */
        func_11D534(widths, 0, 8);
        vaFontSet_Metropolis(1);
        for (i = 0; i < 3; i++) {
            int length = vaGetTextWidthFunc_Metropolis(D_002B3100[i], -1, 1.f);
            if (maxWidth < length) {
                maxWidth = length;
                cell = uiGetPreloadedImageMenuCellString_Metropolis(
                    vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 0);
                func_120048(cell, D_00243EB0, D_002B3100[i]);
            }
        }
        uiFitPreloadedImageMenuColumns_Metropolis(config.visible, config.columns, &scale, widths, D_001D8580 - D_001D857C);
        D_001D8584 = .53f;
        if (scale > 1.f)
            scale = 1.f;
        sy = scale;
        {
            register int imageSlot __asm__("$4") = slot;
            __asm__("" : "+r"(imageSlot));
            config.scale = scale;
            config.widths[0] = ({register float first __asm__("$f1") = widths[0]; first;});
            config.widths[1] = widths[1];

            uiConfigurePreloadedImageMenuSource_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(imageSlot), &config);
        }
        uiSetPreloadedImageMenuHighlightLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, .5f,
            ({ register float h __asm__("$f13") = .815506f; h; }), .09f, .0425f, .35f);
        uiSetPreloadedImageMenuScrollTickLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, .023f, .00666f, .03f);
        uiSetPreloadedImageMenuRootLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), x, y,
            ({ register float w __asm__("$f14") = .815506f; w; }), size);
        uiAlignPreloadedImageMenuColumns_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1, 3);
        uiAlignPreloadedImageMenuColumns_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2, 3);
        uiSetPreloadedImageMenuColumnVisible_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1);
        uiSetPreloadedImageMenuColumnVisible_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 1);

        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 0);
        func_120048(cell, D_00243EB0,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(5603); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1);
        func_120048(cell, D_00243EB8,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(401); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 2);
        func_120048(cell, D_00243EB8,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(400); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 3);
        func_120048(cell, D_00243EB8,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(572); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 4);
        {
            char *label = vaUiMsgStringFunc_Metropolis(399);
            register char *fmt __asm__("$5") = D_00243EB8;
            char *msg = label;
            __asm__("" : "+r"(fmt), "+r"(cell));
            func_120048(cell, fmt, msg);
        }

        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 0);
        func_120048(cell, D_00243EB0,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(4953); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 1);
        func_120048(cell, D_00243EB0,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(402); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2);
        func_120048(cell, D_00243EB0,
            ({ register char *msg __asm__("$6") = vaUiMsgStringFunc_Metropolis(402); msg; }));
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 3);
        func_120048(cell, D_00243EC0);
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 4);
        func_120048(cell, D_00243EB0, vaUiMsgStringFunc_Metropolis(374));
        if (*D_002412A0 >= 2)
            sy *= 2.f;
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 2, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 3, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 4, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 5, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 1, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 2, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 3, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 4, scale, sy);
        uiSetPreloadedImageMenuCellScale_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, 5, scale, sy);
    }
}
