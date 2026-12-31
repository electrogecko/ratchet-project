// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D826D D_001DA620

typedef struct {
    int pad, initialized;
    char rest[16];
} Engine;

typedef struct Widget {
    int pad[2];
    int (**vtable)(struct Widget *, int);
    char rest[20];
    float x, y;
} Widget;

extern unsigned char D_001D826D;
extern const char D_00243B00[];
extern int uiEnsureTextWidget64_Metropolis(int id);
extern int vaWidgetSetFrameTextureHandle_Metropolis(int id, float value);
extern int vaWidgetSetText_Metropolis(int id, const char *text);
extern void uiWidgetSetPackedFlag_Metropolis(Widget *widget, int mask, int set);
extern int *D_002412A0;
extern Engine D_002493D0;
extern int D_001DA620;
extern void uiMenuLifecycleNoop_Metropolis(int active);
extern int uiEnsureFrameWidget30_Metropolis(int id);
extern int uiEnsureFrameWidget48_Metropolis(int id);
extern int uiEnsureFrameWidget54_Metropolis(int id);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetFrameTexture_Metropolis(int id, void *source, int index);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern int vaWidgetSetAlignmentFlags_Metropolis(int id, int x, int y);
extern int vaWidgetSetTexture_Metropolis(int id, int texture);
extern Engine *uiInitEngineState_Metropolis(void);
extern int uiGetEngineCurrentGroupHandle_Metropolis(Engine *engine);
extern Widget *uiFindWidgetByIdInGroup_Metropolis(int group, int id);
extern int vaAddFrameToContainer_Metropolis(int parent, int child);
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int id);
extern void uiSetMenuHandleState_Metropolis(int handle, int state);

static inline Engine *getEngine(void)
{
    if (D_002493D0.initialized)
        return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

static inline Widget *findTimerText(int id)
{
    Engine *engine = getEngine();
    Widget *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(engine), id);
    if (w && w->vtable[4](w, D_001DA620))
        return w;
    return 0;
}

void uiEnterMatchTimerHud_Metropolis(int handle)
{
    Widget *text;

    uiMenuLifecycleNoop_Metropolis(1);
    D_001D826D = 1;
    uiEnsureFrameWidget30_Metropolis(0x40000);
    uiEnsureFrameWidget48_Metropolis(0x40001);
    uiEnsureFrameWidget48_Metropolis(0x40002);
    uiEnsureFrameWidget48_Metropolis(0x40003);
    uiEnsureFrameWidget48_Metropolis(0x40004);
    uiEnsureFrameWidget54_Metropolis(0x40009);
    uiEnsureFrameWidget54_Metropolis(0x40005);
    uiEnsureFrameWidget54_Metropolis(0x40006);
    uiEnsureFrameWidget54_Metropolis(0x40007);
    uiEnsureFrameWidget54_Metropolis(0x40008);
    uiEnsureFrameWidget54_Metropolis(0x4000A);
    uiEnsureTextWidget64_Metropolis(0x4000B);

    vaWidgetSetFrameTexture_Metropolis(0x40003, levelGetTextureProviderBase_Metropolis(), 12);
    vaWidgetSetFrameTexture_Metropolis(0x40004, levelGetTextureProviderBase_Metropolis(), 12);
    vaWidgetSetFrameTexture_Metropolis(0x40001, levelGetTextureProviderBase_Metropolis(), 106);
    vaWidgetSetFrameTexture_Metropolis(0x40002, levelGetTextureProviderBase_Metropolis(), 107);
    vaWidgetSetPosition_Metropolis(0x40003, 0.26f, 0.841f);
    vaWidgetSetPosition_Metropolis(0x40004, 0.042f, 0.841f);
    vaWidgetSetPosition_Metropolis(0x40009, 0.153f, 0.874f);
    vaWidgetSetPosition_Metropolis(0x40005, 0.153f, 0.826f);
    vaWidgetSetPosition_Metropolis(0x40006, 0.153f, 0.84f);
    vaWidgetSetPosition_Metropolis(0x40007, 0.153f, 0.908f);
    vaWidgetSetPosition_Metropolis(0x40008, 0.153f, 0.9236f);
    vaWidgetSetScale_Metropolis(0x40005, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40006, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40007, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40008, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40003, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x40004, -1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x40009, 0.22f, 0.062f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40003, 0.03f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40004, 0.03f);
    vaWidgetSetPosition_Metropolis(0x40001, 0.76f, 0.928f);
    vaWidgetSetPosition_Metropolis(0x40002, 0.76f, 0.928f);

    vaWidgetSetColor_Metropolis(0x40005, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40006, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40007, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40008, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40003, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40004, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40001, 0x332299DE);
    vaWidgetSetColor_Metropolis(0x40002, 0x331465B7);
    vaWidgetSetColor_Metropolis(0x40009, 0x331465B7);
    vaWidgetSetScale_Metropolis(0x40001, 1.15f, 1.15f);
    vaWidgetSetScale_Metropolis(0x40002, 1.15f, 1.15f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40001, 0.155f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40002, 0.155f);
    vaWidgetSetColor_Metropolis(0x4000A, 0x706EC8FF);
    vaWidgetSetTexture_Metropolis(0x4000A, 0xEC5A);

    if (*D_002412A0 == 2) {
        vaWidgetSetPosition_Metropolis(0x4000A, 0.08f, 0.874f);
        vaWidgetSetScale_Metropolis(0x4000A, 0.04f, 0.04f);
        vaWidgetSetPosition_Metropolis(0x4000B, 0.248f, 0.874f);
        vaWidgetSetScale_Metropolis(0x4000B, 1.0f, 1.0f);
    } else {
        vaWidgetSetPosition_Metropolis(0x4000A, 0.58f, 0.93f);
        vaWidgetSetScale_Metropolis(0x4000A, 0.04f, 0.04f);
        vaWidgetSetPosition_Metropolis(0x4000B, 0.76f, 0.93f);
        vaWidgetSetScale_Metropolis(0x4000B, 1.0f, 1.0f);
    }
    vaWidgetSetColor_Metropolis(0x4000B, 0x8066CCFF);
    vaWidgetSetText_Metropolis(0x4000B, D_00243B00);
    vaWidgetSetAlignmentFlags_Metropolis(0x4000B, 2, 3);
    /* Retail assumes the timer exists and passes the type check. */
    text = findTimerText(0x4000B);
    uiWidgetSetPackedFlag_Metropolis(text, 64, 1);
    text->x = 0.005f;
    text->y = 0.005f;

    vaAddFrameToContainer_Metropolis(0x40000, 0x40009);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40003);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40004);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40005);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40006);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40007);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40008);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40002);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40001);
    vaAddFrameToContainer_Metropolis(0x40000, 0x4000A);
    vaAddFrameToContainer_Metropolis(0x40000, 0x4000B);
    vaSetLayerInActiveGroup_Metropolis(22, 0x40000);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiMenuLifecycleNoop_Metropolis(0);
}
