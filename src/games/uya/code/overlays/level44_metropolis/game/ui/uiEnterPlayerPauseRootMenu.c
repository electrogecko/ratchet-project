// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_1D8300 D_001D8314 D_001D8318

typedef struct {
    int widget;
    int message;
    int extra[2];
} PauseChoice;

extern PauseChoice D_3B78F8[];
extern int D_1D8300[4];
extern float D_001D8314, D_001D8318;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern int vaCreateWidget3d2d_Metropolis(int id, int type, int color, float x, float y, float w, float h, float scale);
extern int vaCreateWidgetRectangle_Metropolis(int id, int color, int flags, float x, float y, float w, float h);
extern int uiEnsureFrameWidget30_Metropolis(int frame);
extern int vaAddFiveFramesToContainer_Metropolis(void *frame, void *a, void *b, void *c, void *d, void *e);
extern int vaSetLayerInActiveGroup_Metropolis(int layer, int frame);
extern char *vaUiMsgStringFunc_Metropolis(int message);
extern int vaCreateWidgetText_Metropolis(int id, const char *text, int color, float x, float y, float w, float h);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int value);
extern int vaAddFrameToContainer_Metropolis(int frame, int child);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern void uiApplyPlayerPauseHighlightLayout_Metropolis(void);
extern void uiShowPlayerPauseMainChoices_Metropolis(void);

void uiEnterPlayerPauseRootMenu_Metropolis(void)
{
    int i, j;
    float y;

    D_1D8300[uiGetActiveGroupIndex_Metropolis()] = 10;
    vaCreateWidget3d2d_Metropolis(0xD0000, 61, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidget3d2d_Metropolis(0xD0001, 62, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidget3d2d_Metropolis(0xD0002, 63, 0x331465B7, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidget3d2d_Metropolis(0xD0003, 64, 0x802299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidgetRectangle_Metropolis(0xD0028, 0x402299DE, 0, 0.5f, 0.5f, 0.333333f, 0.025f);
    uiEnsureFrameWidget30_Metropolis(0xD000B);
    vaAddFiveFramesToContainer_Metropolis(
        (void *)0xD000B, (void *)0xD0000, (void *)0xD0001, (void *)0xD0002, (void *)0xD0003, (void *)0xD0028);
    vaSetLayerInActiveGroup_Metropolis(16, 0xD000B);

    uiEnsureFrameWidget30_Metropolis(0xD0025);
    for (i = 0; i < 6; i++) {
        vaCreateWidgetText_Metropolis(D_3B78F8[i].widget, vaUiMsgStringFunc_Metropolis(D_3B78F8[i].message),
            0x8066CCFF, 0.0f, 0.0f, 1.0f, 1.0f);
        vaWidgetSetFrameContainerFlags_Metropolis(D_3B78F8[i].widget, 0x2040, 1);
        vaAddFrameToContainer_Metropolis(0xD0025, D_3B78F8[i].widget);
    }
    vaSetLayerInActiveGroup_Metropolis(17, 0xD0025);

    y = D_001D8314;
    for (j = 0; j < 3; j++) {
        vaWidgetSetPosition_Metropolis(D_3B78F8[j].widget, 0.5f, y);
        y += D_001D8318;
    }
    vaWidgetSetPosition_Metropolis(D_3B78F8[3].widget, 0.5f, D_001D8314);
    vaWidgetSetPosition_Metropolis(D_3B78F8[4].widget, 0.35f, D_001D8314 + 2.0f * D_001D8318);
    vaWidgetSetPosition_Metropolis(D_3B78F8[5].widget, 0.65f, D_001D8314 + 2.0f * D_001D8318);
    uiApplyPlayerPauseHighlightLayout_Metropolis();
    uiShowPlayerPauseMainChoices_Metropolis();
}
