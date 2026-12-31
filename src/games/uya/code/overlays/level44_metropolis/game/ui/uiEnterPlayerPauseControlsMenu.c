// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001D8574 D_001D8578 D_001D857C D_001D8580 D_001D8584 D_001D8588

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

typedef struct {
    unsigned char reserved[164];
    unsigned char profile[8];
} Controls;

typedef struct {
    int value, min, max;
} Setting;

extern Controls D_1A5990;
extern int D_248F10[4], D_248F00[4];
extern UiWidgetSpec_Metropolis D_3B7BD8[];
extern Setting D_3B7C98[][4];
extern float D_001D8574, D_001D8578, D_001D857C, D_001D8580, D_001D8584, D_001D8588;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetMissionDef_Metropolis(int group);
extern void uiBuildPauseControlsTextTables_Metropolis(void);
extern void uiRefreshPauseControlsMissionDef_Metropolis(void);
extern void func_004AF3A8(void);
extern const char *vaUiMsgStringFunc_Metropolis(int id);
extern void uiBuildPauseMenuChrome_Metropolis(int layer, int frame, int a, int b, int c, int d, int e, int f,
    int title, const char *label, int g, int first, int h, int second, float width);
extern void uiBuildWidgetSpecListControls_Metropolis(UiWidgetSpec_Metropolis *list);
extern int vaSetLayerInActiveGroup_Metropolis(int id, int value);
extern int vaWidgetSetFrameId_Metropolis(int id, float x, float y);
extern int vaWidgetSetTextFontMode_Metropolis(int id, int mode);
extern void *uiGetPlayerHudImageProvider_Metropolis(int id);
extern int uiSetFrameWidgetDataSource_Metropolis(int id, void *source);
extern void uiRenderPauseControlsBindingRows_Metropolis(void);
extern int vaCreateWidgetFrameContainer_Metropolis(int id);
extern void vaCreateWidget3c_Metropolis(int id, int arg, float x, float y, float w, float h, float sx, float sy);
extern void vaCreateWidgetRectangle_Metropolis(int id, int arg, float x, float y, float w, float h, int textId);
extern void vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);
extern void vaAddThreeFramesToContainer_Metropolis(int parent, int first, int second, int third);
extern void vaAddFrameToContainer_Metropolis(int parent, int child);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern void uiPatchPlayerPauseControlsOptionLabels_Metropolis(void);
extern void uiMeasureAllPauseControlsBindingLabels_Metropolis(void);

void uiEnterPlayerPauseControlsMenu_Metropolis(void)
{
    float dx = 0.0035f;
    float dy = 0.006f;
    int group = uiGetActiveGroupIndex_Metropolis();
    unsigned char *player = vaGetMissionDef_Metropolis(group);
    int mode = D_1A5990.profile[*(int *)(player + 0x2544)];
    int row = 3;

    /* Save the starting profile for comparison when leaving the menu. */
    if (mode == 2)
        goto selected;
    if (mode == 1) {
    selected:
        D_248F10[group] = mode;
    } else {
        D_248F10[group] = 0;
    }
    D_248F00[group] = D_248F10[group];
    uiBuildPauseControlsTextTables_Metropolis();
    uiRefreshPauseControlsMissionDef_Metropolis();
    func_004AF3A8();

    uiBuildPauseMenuChrome_Metropolis(16, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, vaUiMsgStringFunc_Metropolis(274), 0xD0006, 255, 0xD0007, 3285, 0.0f);
    uiBuildWidgetSpecListControls_Metropolis(D_3B7BD8);
    vaSetLayerInActiveGroup_Metropolis(17, 0x540000);
    vaWidgetSetFrameId_Metropolis(0x540002, 0.0035f, 0.006f);
    vaWidgetSetTextFontMode_Metropolis(0x54000A, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54000E, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540012, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540016, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54001A, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54001E, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540022, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540026, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54002A, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54002E, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540032, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540036, 1);

    uiSetFrameWidgetDataSource_Metropolis(0x540003, uiGetPlayerHudImageProvider_Metropolis(0));
    uiRenderPauseControlsBindingRows_Metropolis();
    vaCreateWidgetFrameContainer_Metropolis(0x54003A);
    vaCreateWidget3c_Metropolis(0x54003D, 0x706EC8FF, D_001D857C + D_001D8584,
        D_001D8574 + D_001D8578 * row, 0.01953f, 0.040868f, 0.0035f, 0.006f);
    vaCreateWidget3c_Metropolis(0x54003C, 0x332299DE, (D_001D857C + D_001D8584 + D_001D8580) * 0.5f,
        D_001D8574 + D_001D8578 * row, D_001D8580 - (D_001D857C + D_001D8584), D_001D8588, 0.0035f, 0.006f);
    vaCreateWidgetRectangle_Metropolis(0x54003B, 0x332299DE, D_001D857C + D_001D8584 + dx,
        D_001D8574 + D_001D8578 * row, D_001D8580 - (D_001D857C + D_001D8584) - (dx + dx),
        D_001D8588 - (dy + dy), 0);
    vaWidgetSetAlignmentFlags_Metropolis(0x54003B, 1, 3);
    vaAddThreeFramesToContainer_Metropolis(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    vaAddFrameToContainer_Metropolis(0x540000, 0x54003A);
    vaWidgetSetColor_Metropolis(0x54003C, 0x331465B7);
    vaWidgetSetColor_Metropolis(0x54003B, 0x60000000);

    /* Read the slot again after layout. Profiles 1 and 2 swap display order. */
    switch (D_1A5990.profile[*(int *)(player + 0x2544)]) {
    case 0: D_248F10[group] = 0; D_3B7C98[0][group].value = 0; break;
    case 1: D_248F10[group] = 1; D_3B7C98[0][group].value = 2; break;
    case 2: D_248F10[group] = 2; D_3B7C98[0][group].value = 1; break;
    }
    uiPatchPlayerPauseControlsOptionLabels_Metropolis();
    uiMeasureAllPauseControlsBindingLabels_Metropolis();
}
