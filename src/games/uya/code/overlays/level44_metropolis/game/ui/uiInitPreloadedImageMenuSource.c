// shelf-compile-profile: g8_opt_stack_eeas_loop6_mips4_g0

extern void uiSetPreloadedImageMenuRootLayout_Metropolis(volatile char *p, float x, float y, float w, float h);
/* This caller passes a trailing flag in a1. The current callee ignores it. */
extern void uiSetPreloadedImageMenuHighlightLayout_Metropolis(void *p, float x, float y, float w, float h, float scale, int flag);
extern void uiSetPreloadedImageMenuScrollTickLayout_Metropolis(volatile char *p, int show, float size, float dy, float dx);

typedef struct {
    int pad[8];
    int a[4], b[4], c[4];
} MenuRows;

void *uiInitPreloadedImageMenuSource_Metropolis(char *menu)
{
    int i;

    *(int *)(menu + 4) = 0;
    *(int *)(menu + 12) = 0;
    *(int *)(menu + 16) = 0;
    *(int *)(menu + 20) = 0;
    *(int *)(menu + 24) = 0;
    *(int *)(menu + 28) = 0;

    for (i = 0; i < 4; i++) {
        ((MenuRows *)menu)->a[i] = 0;
        ((MenuRows *)menu)->b[i] = 0;
        ((MenuRows *)menu)->c[i] = 0;
    }
    *(int *)(menu + 80) = 0;
    *(int *)(menu + 84) = 0;
    menu[0] = 0;
    *(int *)(menu + 88) = 0;
    *(float *)(menu + 160) = 0.01f;
    *(float *)(menu + 164) = 0.006667f;

    uiSetPreloadedImageMenuRootLayout_Metropolis(menu, 0.5f, 0.6f, 1.0f, 0.41f);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(menu, 0.5f, 0.99f, 0.045f, 0.48f, 0.35f, 1);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(menu, 1, 0.0265f, 0.00666f, 0.01f);

    menu[169] = 0;
    *(int *)(menu + 120) = 0;
    return menu;
}
