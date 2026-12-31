// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7F10 D_001D7F68 D_001D7FA0 D_001DA5F0 D_001D7F40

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

extern unsigned char D_001D7F10[4];
extern char D_002B1F40[][24];
extern unsigned char D_001D7F40;
extern unsigned char D_002437D0[4];
extern int vaWidgetSetFrameTextureHandle_Metropolis(int id, float value);
extern int vaAddTwoFramesToContainer_Metropolis(int parent, int a, int b);
extern int uiEnsureTextWidget64_Metropolis(int id);
extern int vaWidgetSetText_Metropolis(int id, const char *text);
extern int vaAddFiveFramesToContainer_Metropolis(int parent, int a, int b, int c, int d, int e);
extern int vaWidgetSetVisible_Metropolis(int id, int visible);
extern int vaCreateWidgetRectangle_Metropolis(int id, int color, int image, float x, float y, float sx, float sy);
extern int vaAddThreeFramesToContainer_Metropolis(int parent, int a, int b, int c);
extern void vaCreateWidgetFrameContainer_Metropolis(int id);
extern void uiApplyPlayerStatusExpandedLayout_Metropolis(void);
extern void uiApplyPlayerStatusBaseLayout_Metropolis(void);
extern void func_0049EF38(int player, int value, int index, int mode);
extern int *D_002412A0;
extern float D_001D7F68, D_001D7FA0;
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
extern int vaSetLayerInActiveGroup_Metropolis(int layer, int id);
extern void uiSetMenuHandleState_Metropolis(int handle, int state);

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

/* The EE passes image in a2 independently of the four floats in f12-f15.
 * Listing image last here reproduces the loop's argument scheduling. */
extern int createBar(int id, int color, float x, float y, float sx, float sy, int image)
    __asm__("vaCreateWidgetRectangle_Metropolis");

void uiEnterPlayerStatusHud_Metropolis(int handle)
{
    int group = uiGetActiveGroupIndex_Metropolis();
    int i;
    float aspect;
    Widget *digit;

    D_001D7F10[group] = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    memFill32_Metropolis(D_002B1F40[group], 0, 24);

    uiEnsureFrameWidget30_Metropolis(0x20000);

    uiEnsureFrameWidget30_Metropolis(0x20001);

    uiEnsureFrameWidget30_Metropolis(0x20002);
    uiEnsureFrameWidget48_Metropolis(0x20003);
    vaWidgetSetFrameTexture_Metropolis(0x20003, levelGetTextureProviderBase_Metropolis(), 32);
    vaWidgetSetColor_Metropolis(0x20003, 0x331465b7);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20003, D_001D7F68);
    uiEnsureFrameWidget48_Metropolis(0x20004);
    vaWidgetSetFrameTexture_Metropolis(0x20004, levelGetTextureProviderBase_Metropolis(), 31);
    vaWidgetSetColor_Metropolis(0x20004, 0x332299de);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20004, D_001D7F68);
    vaAddTwoFramesToContainer_Metropolis(0x20002, 0x20003, 0x20004);
    uiEnsureFrameWidget54_Metropolis(0x20006);
    vaWidgetSetColor_Metropolis(0x20006, 0x706ec8ff);
    digit = findDigit(0x20006);
    digit->frame = 0;
    uiEnsureFrameWidget54_Metropolis(0x20007);
    vaWidgetSetColor_Metropolis(0x20007, 0x506ec8ff);
    digit = findDigit(0x20007);
    digit->frame = 0;
    uiEnsureFrameWidget54_Metropolis(0x20008);
    vaWidgetSetColor_Metropolis(0x20008, 0x306ec8ff);
    digit = findDigit(0x20008);
    digit->frame = 0;

    uiEnsureTextWidget64_Metropolis(0x20005);
    vaWidgetSetColor_Metropolis(0x20005, 0x7075d5ff);
    vaWidgetSetAlignmentFlags_Metropolis(0x20005, 2, 1);
    vaWidgetSetText_Metropolis(0x20005, D_002B1F40[group]);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20005, 64, 1);

    uiEnsureTextWidget64_Metropolis(0x2000a);
    vaWidgetSetColor_Metropolis(0x2000a, 0x8066ccff);
    vaWidgetSetText_Metropolis(0x2000a, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x2000a, 64, 1);
    vaAddFiveFramesToContainer_Metropolis(0x20002, 0x20006, 0x20007, 0x20008, 0x20005, 0x2000a);
    uiEnsureFrameWidget48_Metropolis(0x20009);
    vaWidgetSetColor_Metropolis(0x20009, 0x706ec8ff);
    vaWidgetSetFrameTexture_Metropolis(0x20009, levelGetTextureProviderBase_Metropolis(), 0x6f);
    uiEnsureFrameWidget54_Metropolis(0x2000b);
    vaWidgetSetColor_Metropolis(0x2000b, 0x332299de);
    vaWidgetSetAlignmentFlags_Metropolis(0x2000b, 1, 3);
    vaWidgetSetVisible_Metropolis(0x2000b, 0);
    vaAddTwoFramesToContainer_Metropolis(0x20002, 0x20009, 0x2000b);
    uiEnsureFrameWidget48_Metropolis(0x20011);
    vaWidgetSetFrameTexture_Metropolis(0x20011, levelGetTextureProviderBase_Metropolis(), 79);
    vaWidgetSetColor_Metropolis(0x20011, 0x331465b7);
    uiEnsureFrameWidget48_Metropolis(0x20010);
    vaWidgetSetFrameTexture_Metropolis(0x20010, levelGetTextureProviderBase_Metropolis(), 78);
    vaWidgetSetColor_Metropolis(0x20010, 0x332299de);
    vaCreateWidgetRectangle_Metropolis(0x20012, 0x332299de, 0, 0.074f, 0.224f, 0.05f, 0.005f);
    vaAddThreeFramesToContainer_Metropolis(0x20002, 0x20011, 0x20010, 0x20012);
    vaAddFrameToContainer_Metropolis(0x20001, 0x20002);

    uiEnsureFrameWidget30_Metropolis(0x20013);
    uiEnsureFrameWidget48_Metropolis(0x20014);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20014, 1, 0);
    vaWidgetSetFrameTexture_Metropolis(0x20014, levelGetTextureProviderBase_Metropolis(), 47);
    vaWidgetSetColor_Metropolis(0x20014, 0x332299de);
    vaWidgetSetPosition_Metropolis(0x20014, 0.1f, 0.88f);
    vaWidgetSetScale_Metropolis(0x20014, -1.2f, 1.2f);
    uiEnsureFrameWidget48_Metropolis(0x20015);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20015, 1, 0);
    vaWidgetSetFrameTexture_Metropolis(0x20015, levelGetTextureProviderBase_Metropolis(), 48);
    vaWidgetSetColor_Metropolis(0x20015, 0x331465b7);
    vaWidgetSetPosition_Metropolis(0x20015, 0.1f, 0.88f);
    vaWidgetSetScale_Metropolis(0x20015, -1.2f, 1.2f);
    vaAddTwoFramesToContainer_Metropolis(0x20013, 0x20015, 0x20014);
    vaCreateWidgetRectangle_Metropolis(0x20016, 0x706ec8ff, 0, 0.1f, 0.876f, 0.1f, 0.12f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20016, 1, 0);
    vaCreateWidgetRectangle_Metropolis(0x20017, 0x8000ff00, 0, 0.1f, 0.866f, 0.03f, 0.03f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20017, 1, 0);
    vaWidgetSetTexture_Metropolis(0x20017, 0xed35);
    vaCreateWidgetRectangle_Metropolis(0x20018, 0x8000ff00, 0, 0.075f, 0.085f, 0.025f, 0.025f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20018, 1, 0);
    vaWidgetSetTexture_Metropolis(0x20018, 0xed35);
    vaAddThreeFramesToContainer_Metropolis(0x20013, 0x20016, 0x20017, 0x20018);
    vaAddFrameToContainer_Metropolis(0x20001, 0x20013);
    vaAddFrameToContainer_Metropolis(0x20000, 0x20001);

    vaCreateWidgetFrameContainer_Metropolis(0x2000c);
    uiEnsureFrameWidget48_Metropolis(0x2000e);
    vaWidgetSetFrameTexture_Metropolis(0x2000e, levelGetTextureProviderBase_Metropolis(), 16);
    vaWidgetSetColor_Metropolis(0x2000e, 0x331465b7);
    uiEnsureFrameWidget48_Metropolis(0x2000d);
    vaWidgetSetFrameTexture_Metropolis(0x2000d, levelGetTextureProviderBase_Metropolis(), 17);
    vaWidgetSetColor_Metropolis(0x2000d, 0x332299de);
    uiEnsureFrameWidget54_Metropolis(0x2000f);
    vaWidgetSetColor_Metropolis(0x2000f, 0x8066ccff);
    vaWidgetSetAlignmentFlags_Metropolis(0x2000f, 3, 2);
    vaWidgetSetScale_Metropolis(0x2000f, 0.0f, 0.0f);
    vaAddThreeFramesToContainer_Metropolis(0x2000c, 0x2000e, 0x2000d, 0x2000f);
    vaWidgetSetVisible_Metropolis(0x2000c, 0);
    vaAddFrameToContainer_Metropolis(0x20000, 0x2000c);

    vaCreateWidgetFrameContainer_Metropolis(0x20019);
    vaCreateWidgetFrameContainer_Metropolis(0x2001a);

    aspect = 1.2307693f;
    if (*D_002412A0 == 2)
        aspect = 1.3461539f;
    for (i = 0; i < 17; i++) {
        int id = 0x2001B + i;
        float width = D_001D7FA0;
        createBar(id, 0x706EC8FF, 0.5f - (4.0f - i * 0.5f) * width, 0.5f, width, width * aspect, 0);
        vaAddFrameToContainer_Metropolis(0x20019 + (i & 1), id);
    }
    vaWidgetSetVisible_Metropolis(0x20019, 0);
    vaWidgetSetVisible_Metropolis(0x2001A, 0);
    vaAddTwoFramesToContainer_Metropolis(0x20000, 0x20019, 0x2001A);
    vaSetLayerInActiveGroup_Metropolis(6, 0x20000);
    if (*D_002412A0 == 2)
        uiApplyPlayerStatusExpandedLayout_Metropolis();
    else
        uiApplyPlayerStatusBaseLayout_Metropolis();

    /* The GP-relative first byte aliases D_002437D0[0] at runtime. */
    D_001D7F40 = 0;
    D_002437D0[1] = 0;
    D_002437D0[2] = 0;
    D_002437D0[3] = 0;
    func_0049EF38(0, 0, 0, -1);
    func_0049EF38(0, 0, 1, -1);
    func_0049EF38(0, 0, 2, -1);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiMenuLifecycleNoop_Metropolis(0);
}
