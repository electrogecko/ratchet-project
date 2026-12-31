// shelf-compile-profile: g8_quadframe_eeas_loop6_g0

extern unsigned char *D_00242BD0;
extern void guiRenderHudPromptTextLayout_Metropolis(
    void *objects, void *window, void *fontA, void *fontArg, int mode, int measureOnly,
    void *fontB, int flagB, int argA, int argB, int flagC);

void uiDrawHudPromptText_Metropolis(
    void *window, void *fontA, void *fontArg, int mode, int measureOnly,
    void *fontB, int flagB, int argA, int argB, unsigned char flagC)
{
    unsigned char *hud = D_00242BD0;

    if (hud)
        guiRenderHudPromptTextLayout_Metropolis(
            hud + 0x1FCA8, window, fontA, fontArg, mode, measureOnly, fontB, flagB,
            argA, argB, flagC);
}
