// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7EA8 D_001D7EC0 D_001D7EC4 D_001DA5F0

typedef struct {
    int pad, initialized;
    char rest[16];
} Engine;

typedef struct Widget {
    int pad[2];
    int (**vtable)(struct Widget *, int);
    char rest[62];
    short frame;
} Widget;

extern unsigned char D_001D7EA8[4];
extern int D_002488F8[1];
extern int *D_002412A0;
extern float D_001D7EC0, D_001D7EC4;
extern Engine D_002493D0;
extern int D_001DA5F0;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiMenuLifecycleNoop_Metropolis(int active);
extern void memFill32_Metropolis(void *dst, int value, int size);
extern int uiEnsureFrameWidget30_Metropolis(int id);
extern int uiEnsureFrameWidget48_Metropolis(int id);
extern int uiEnsureFrameWidget54_Metropolis(int id);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetFrameTexture_Metropolis(int id, void *source, int index);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int flags, int set);
extern int vaWidgetSetAlignmentFlags_Metropolis(int id, int x, int y);
extern int vaWidgetSetTexture_Metropolis(int id, int texture);
extern Engine *uiInitEngineState_Metropolis(void);
extern int uiGetEngineCurrentGroupHandle_Metropolis(Engine *engine);
extern Widget *uiFindWidgetByIdInGroup_Metropolis(int group, int id);
extern int vaAddFrameToContainer_Metropolis(int parent, int child);
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int id);
extern void uiSetMenuHandleState_Metropolis(int handle, int state);
extern void uiUpdatePlayerPercentDigits_Metropolis(void);

static inline Engine *getEngine(void)
{
    if (D_002493D0.initialized)
        return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

static inline Widget *findDigit(int id)
{
    Engine *engine = getEngine();
    Widget *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(engine), id);
    if (w && w->vtable[4](w, D_001DA5F0))
        return w;
    return 0;
}

void uiEnterPlayerPercentHud_Metropolis(int handle)
{
    float y;
    Widget *digit;

    D_001D7EA8[uiGetActiveGroupIndex_Metropolis()] = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    memFill32_Metropolis(D_002488F8, 0, 4);
    uiEnsureFrameWidget30_Metropolis(0x90000);
    uiEnsureFrameWidget48_Metropolis(0x90001);
    uiEnsureFrameWidget48_Metropolis(0x90002);
    uiEnsureFrameWidget54_Metropolis(0x90006);
    uiEnsureFrameWidget54_Metropolis(0x90003);
    uiEnsureFrameWidget54_Metropolis(0x90004);
    uiEnsureFrameWidget54_Metropolis(0x90005);
    vaWidgetSetFrameTexture_Metropolis(0x90002, levelGetTextureProviderBase_Metropolis(), 82);
    vaWidgetSetFrameTexture_Metropolis(0x90001, levelGetTextureProviderBase_Metropolis(), 83);

    if (*D_002412A0 == 2) {
        y = 0.085f;
        vaWidgetSetPosition_Metropolis(0x90002, D_001D7EC0, D_001D7EC4);
        vaWidgetSetPosition_Metropolis(0x90001, D_001D7EC0, D_001D7EC4);
        vaWidgetSetPosition_Metropolis(0x90006, 0.358f, 0.095f);
        vaWidgetSetScale_Metropolis(0x90006, 0.28f, 0.07f);
    } else {
        y = 0.068f;
        vaWidgetSetPosition_Metropolis(0x90006, 0.358f, 0.074f);
        vaWidgetSetScale_Metropolis(0x90006, 0.28f, 0.048f);
    }
    vaWidgetSetPosition_Metropolis(0x90003, 0.52799f, y);
    vaWidgetSetPosition_Metropolis(0x90004, 0.48049f, y);
    vaWidgetSetPosition_Metropolis(0x90005, 0.43747f, y);
    vaWidgetSetColor_Metropolis(0x90001, 0x331465B7);
    vaWidgetSetColor_Metropolis(0x90002, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x90003, 0x8066CCFF);
    vaWidgetSetColor_Metropolis(0x90004, 0x706EC8FF);
    vaWidgetSetColor_Metropolis(0x90005, 0x8066CCFF);
    vaWidgetSetScale_Metropolis(0x90003, 0.035f, 0.035f);
    vaWidgetSetScale_Metropolis(0x90004, 0.035f, 0.035f);
    vaWidgetSetScale_Metropolis(0x90005, 0.035f, 0.035f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x90003, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x90004, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x90005, 64, 1);
    vaWidgetSetColor_Metropolis(0x90006, 0x3666CCFF);
    vaWidgetSetAlignmentFlags_Metropolis(0x90006, 1, 3);

    /* Retail assumes all three digit widgets pass the type check. */
    vaWidgetSetTexture_Metropolis(0x90003, 0xED1C);
    digit = findDigit(0x90003);
    digit->frame = 0;
    vaWidgetSetTexture_Metropolis(0x90004, 0xED1D);
    digit = findDigit(0x90004);
    digit->frame = 0;
    vaWidgetSetTexture_Metropolis(0x90005, 0xED1E);
    digit = findDigit(0x90005);
    digit->frame = 0;

    vaAddFrameToContainer_Metropolis(0x90000, 0x90001);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90002);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90006);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90003);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90004);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90005);
    vaSetLayerInActiveGroup_Metropolis(7, 0x90000);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiUpdatePlayerPercentDigits_Metropolis();
    uiMenuLifecycleNoop_Metropolis(0);
}
