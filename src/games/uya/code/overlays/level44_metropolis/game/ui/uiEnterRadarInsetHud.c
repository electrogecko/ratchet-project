// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D81BC D_001DA5F0

typedef struct {
    int pad, initialized;
    char rest[16];
} Engine;

typedef struct Widget {
    int pad[2];
    int (**vtable)(struct Widget *, int);
    char rest[68];
    void *provider;
} Widget;

extern unsigned char D_001D81BC;
extern unsigned char D_003B78E0[];
extern void uiSelectActiveGroup_Metropolis(int group);
extern void *uiGetRadarImageProvider_Metropolis(int index);
extern int *D_002412A0;
extern Engine D_002493D0;
extern int D_001DA5F0;
extern void uiMenuLifecycleNoop_Metropolis(int active);
extern int uiEnsureFrameWidget30_Metropolis(int id);
extern int uiEnsureFrameWidget54_Metropolis(int id);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetColor_Metropolis(int id, int color);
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

static inline Widget *findRadarWidget(int id)
{
    Engine *engine = getEngine();
    Widget *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(engine), id);
    if (w && w->vtable[4](w, D_001DA5F0))
        return w;
    return 0;
}

static inline unsigned int radarColor(void)
{
    unsigned char *c = D_003B78E0;
    return ((unsigned int)c[3] << 24) | (c[2] << 16) | (c[1] << 8) | c[0];
}

void uiEnterRadarInsetHud_Metropolis(int handle)
{
    Widget *w;

    D_001D81BC = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    uiEnsureFrameWidget30_Metropolis(0x80000);
    uiEnsureFrameWidget54_Metropolis(0x80001);
    uiEnsureFrameWidget54_Metropolis(0x80002);
    uiEnsureFrameWidget54_Metropolis(0x80003);
    uiSelectActiveGroup_Metropolis(*D_002412A0 >= 2 ? 4 : 0);

    vaWidgetSetColor_Metropolis(0x80001, radarColor());
    vaWidgetSetPosition_Metropolis(0x80001, 0.8333333f, 0.25f);
    vaWidgetSetScale_Metropolis(0x80001, -0.3333333f, -0.5f);
    /* Retail assumes each widget passes its type check. */
    w = findRadarWidget(0x80001);
    w->provider = uiGetRadarImageProvider_Metropolis(1);
    vaWidgetSetTexture_Metropolis(0x80001, 1);

    vaWidgetSetColor_Metropolis(0x80002, radarColor());
    vaWidgetSetPosition_Metropolis(0x80002, 0.16666667f, 0.75f);
    vaWidgetSetScale_Metropolis(0x80002, 0.33333334f, 0.5f);
    w = findRadarWidget(0x80002);
    w->provider = uiGetRadarImageProvider_Metropolis(2);
    vaWidgetSetTexture_Metropolis(0x80002, 1);

    vaWidgetSetColor_Metropolis(0x80003, radarColor());
    vaWidgetSetPosition_Metropolis(0x80003, 0.75f, 0.95f);
    vaWidgetSetScale_Metropolis(0x80003, 0.5f, 0.9f);
    w = findRadarWidget(0x80003);
    w->provider = uiGetRadarImageProvider_Metropolis(1);
    vaWidgetSetTexture_Metropolis(0x80003, 1);

    vaAddFrameToContainer_Metropolis(0x80000, 0x80001);
    vaAddFrameToContainer_Metropolis(0x80000, 0x80002);
    vaAddFrameToContainer_Metropolis(0x80000, 0x80003);
    vaSetLayerInActiveGroup_Metropolis(0, 0x80000);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiMenuLifecycleNoop_Metropolis(0);
}
