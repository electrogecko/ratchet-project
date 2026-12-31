// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001D8460 D_001D8454 D_001D8450 D_001D84A4 D_001D84A8

typedef struct {
    int capacity;
    char *cells;
    int flags, rows, visible, columns;
    float scale, y, step;
    float x[4], widths[4], extra[4];
} MenuConfig;

typedef struct {
    int message;
    unsigned char enabled;
    char pad[11];
} Option;

extern int *D_002412A0;
extern Option D_001D8460[3];
extern float D_001D84A4, D_001D84A8;
extern int D_001D8454, D_001D8450;
extern char D_00243D40[];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern char *uiGetPlayerPauseMenuScratch_Metropolis(int);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern int uiConfigurePreloadedImageMenuSource_Metropolis(void *, MenuConfig *);
extern void uiSetPreloadedImageMenuHighlightLayout_Metropolis(void *, int, 
    float, float, float, float, float);
extern void uiSetPreloadedImageMenuRootLayout_Metropolis(void *, float, float, float, float);
extern void uiSetPreloadedImageMenuScrollTickLayout_Metropolis(void *, int, float, float, float);
extern void uiSetPreloadedImageMenuColumnVisible_Metropolis(void *, int, int);
extern char *uiGetPreloadedImageMenuCellString_Metropolis(void *, int, int);
extern char *vaUiMsgStringFunc_Metropolis(int);
extern int func_120048(char *, char *, ...);
extern void uiSetPreloadedImageMenuColumnState_Metropolis(void *, int, int);
extern void uiSetPreloadedImageMenuCellScale_Metropolis(void *, int, int, float, float);

void uiRenderPlayerPauseOptionRows_Metropolis(void)
{
    MenuConfig config;
    int row = 0, count = 0, slot = 0;
    int group;
    int i;
    float x, y, width, size;

    switch (uiGetActiveGroupIndex_Metropolis()) {
    case 0: slot = 0; break;
    case 1: slot = 1; break;
    case 2: slot = 2; break;
    case 3: slot = 3; break;
    }

    D_001D8450 = -1;
    D_001D8454 = -1;
    while (D_001D8460[count].message > 0) {
        if (D_001D8460[count].message != 328) {
            if (D_001D8460[count].message == 398)
                D_001D8450 = count;
        } else {
            D_001D8454 = count;
        }
        count++;
    }

    group = uiGetActiveGroupIndex_Metropolis();
    x = .500369f;
    y = .499706f;
    width = .814818f;
    size = .709469f;
    if (*D_002412A0 >= 3) {
        y = 0.f;
        width = .804818f;
        size = 10.f;
        switch (group) {
        case 0: case 2: x = .5f; break;
        case 1: case 3: x = 1.5f; break;
        }
    } else if (*D_002412A0 >= 2) {
        y = 0.f;
        width = .804818f;
        size = 10.f;
        switch (group) {
        case 0: x = .5f; break;
        case 1: x = 1.f; break;
        }
    }

    D_001D84A8 = .139494f;
    D_001D84A4 = .5f - (count - 1) * D_001D84A8 * .5f;
    config.capacity = 512;
    config.cells = uiGetPlayerPauseMenuScratch_Metropolis(group);
    config.flags = 20;
    config.columns = 1;
    config.rows = count;
    config.visible = count < 7 ? count : 6;
    config.scale = 1.f;
    config.y = D_001D84A4;
    config.step = D_001D84A8;
    config.x[0] = .5f;
    config.x[1] = 1.f;
    config.x[2] = 1.f;
    config.x[3] = 1.f;
    config.widths[0] = .795206f;
    config.widths[1] = 0.f;
    config.widths[2] = 0.f;
    config.widths[3] = 0.f;
    config.extra[0] = 0.f;
    config.extra[1] = 0.f;
    config.extra[2] = 0.f;
    config.extra[3] = 0.f;

    uiConfigurePreloadedImageMenuSource_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), &config);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, x, width, .045f, .0425f, .35f);
    uiSetPreloadedImageMenuRootLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), x, y, width, size);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 1, .033f, .00666f, .03f);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, 1);

    for (i = 0; i < count; i++) {
        char *cell = uiGetPreloadedImageMenuCellString_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, row);
        int disabled;

        func_120048(cell, D_00243D40, vaUiMsgStringFunc_Metropolis(D_001D8460[i].message));
        disabled = !D_001D8460[i].enabled;
        uiSetPreloadedImageMenuColumnState_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(0), i, disabled);
        if (*D_002412A0 >= 2)
            uiSetPreloadedImageMenuCellScale_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, row + 1, 1.f, 2.f);
        uiSetPreloadedImageMenuHighlightLayout_Metropolis(
            vaGetPreLoadedImageBufferSource_Metropolis(slot), 0, .5f,
            ({ register float w __asm__("$f13") = width; w; }), .09f, .0425f, .35f);
        row++;
    }
}
