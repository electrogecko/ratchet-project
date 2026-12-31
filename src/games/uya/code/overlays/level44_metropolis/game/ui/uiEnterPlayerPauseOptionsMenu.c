// shelf-compile-profile: g32_opt_stack_noexp_eeas_loop6_g1
// shelf-hoist-only: D_001D8458 D_1D8430

typedef struct {
    int id;
    int containerId;
    int kind;
    int arg;
    float x, y, w, h;
    int alignFlags;
    int textId;
    float textScale;
    int flags;
} UiWidgetSpec_Metropolis;

extern int D_001D8458;
extern int D_00243CD0[4];
extern float D_00245DB8;
extern UiWidgetSpec_Metropolis D_3B7B18[];
extern int D_1D8430[4];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiClearPlayerPauseMenuScratch_Metropolis(int player);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int group, int flag);
extern void uiEnterPlayerPauseOptionsNoop_Metropolis(void);
extern void vaFontSet_Metropolis(int font);
extern const char *vaUiMsgStringFunc_Metropolis(int id);
extern int vaGetTextWidthFunc_Metropolis(const char *text, int length, float scale);
extern float lerpFloat_Metropolis(float a, float b, float t);
extern void uiBuildPauseMenuChrome_Metropolis(int layer, int frame, int a, int b, int c, int d, int e, int f,
    int title, const char *label, int g, int first, int h, int second, float width);
extern void uiBuildWidgetSpecList_Metropolis(UiWidgetSpec_Metropolis *list);
extern int vaSetLayerInActiveGroup_Metropolis(int id, int value);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int value);
extern void uiRenderPlayerPauseOptionRows_Metropolis(void);
extern void uiPatchPlayerPauseToggleLabels_Metropolis(void);
extern int vaWidgetSetVisible_Metropolis(int id, int value);
extern int uiFrameWidgetSetFlagAndFadeTicks_Metropolis(int id, int flag, int ticks);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int group);
extern int uiCenterPreloadedImageMenuOnSelection_Metropolis(void *source, int index);

void uiEnterPlayerPauseOptionsMenu_Metropolis(void)
{
    int i;
    float low = 0.0f, high = 0.49f;
    float width, result;
    UiWidgetSpec_Metropolis *spec;

    uiClearPlayerPauseMenuScratch_Metropolis(uiGetActiveGroupIndex_Metropolis());
    uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(uiGetActiveGroupIndex_Metropolis(), 1);
    D_001D8458 = 0;
    for (i = 3; i >= 0; i--)
        D_00243CD0[i] = -1;
    uiEnterPlayerPauseOptionsNoop_Metropolis();
    vaFontSet_Metropolis(0);

    /* Keep the converted width separate from the interpolation argument. */
    {
        register float pixels __asm__("$f1") = vaGetTextWidthFunc_Metropolis(vaUiMsgStringFunc_Metropolis(263), -1, 1.2f);
        __asm__ ("" : "+f"(pixels));
        width = pixels / D_00245DB8;
    }
    if (width > high)
        width = 0.49f;
    result = lerpFloat_Metropolis(6.0f, 11.0f, (width - low) / (high - low));
    /* Reuse the return register for both clamp bounds. */
    {
        register float upper __asm__("$f0") = 11.0f;
        __asm__ ("" : "+f"(upper) : "f"(result));
        if (result > upper)
            result = upper;
        else {
            register float lower __asm__("$f0") = 6.0f;
            __asm__ ("" : "+f"(lower) : "f"(result));
            if (result < lower)
                result = lower;
        }
    }

    uiBuildPauseMenuChrome_Metropolis(16, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, vaUiMsgStringFunc_Metropolis(263), 0xD0006, 292, 0xD0007, 3285, result);
    uiBuildWidgetSpecList_Metropolis(D_3B7B18);
    vaSetLayerInActiveGroup_Metropolis(17, 0x1C0000);
    for (spec = D_3B7B18; spec->id; spec++)
        vaWidgetSetFrameContainerFlags_Metropolis(spec->id, 0x2000, 1);
    uiRenderPlayerPauseOptionRows_Metropolis();
    uiPatchPlayerPauseToggleLabels_Metropolis();
    vaWidgetSetVisible_Metropolis(0x1C0003, 0);
    uiFrameWidgetSetFlagAndFadeTicks_Metropolis(0x1C0003, 1, 10);

    uiCenterPreloadedImageMenuOnSelection_Metropolis(
        vaGetPreLoadedImageBufferSource_Metropolis(uiGetActiveGroupIndex_Metropolis()),
        D_1D8430[uiGetActiveGroupIndex_Metropolis()]);
}
