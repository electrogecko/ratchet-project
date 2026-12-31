// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D8194 D_001DA5F0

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

extern unsigned char D_001D8194;
extern unsigned char D_003B7818[], D_003B7808[], D_003B7810[];
extern unsigned char D_003B77F0[], D_003B77F8[];
extern struct {
    int pad[131];
    struct {
        int pad[16];
        int bases[2], rest[6], markers[8], extra[2], teams[2];
    } *data;
} D_0034F2E0;
extern void *guiGetScratchHeapBase_Metropolis(int size);
extern int uiSetRadarImageProviderSource_Metropolis(void *provider, void *src, int value);
extern void vaCreateWidgetFrameContainer_Metropolis(void *owner);
extern int uiEnsureTextWidget64_Metropolis(int id);
extern char *vaUiMsgStringFunc_Metropolis(int id);
extern int vaWidgetSetText_Metropolis(int id, const char *text);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int flags, int set);
extern int uiTryResolveRadarMobyPosition_Metropolis(int index, float *x, float *y);
extern int vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y);
extern int vaWidgetSetAlignmentFlags_Metropolis(int id, int x, int y);
extern float uiRadarGetMobyIndexMapRotation_Metropolis(int index);
extern int vaWidgetSetRotation_Metropolis(int id, float angle);
extern void uiHideRadarHud_Metropolis(int group);
extern void *uiGetRadarImageProvider_Metropolis(int index);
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

static inline unsigned int radarColor(const unsigned char *c)
{
    return ((unsigned int)c[3] << 24) | (c[2] << 16) | (c[1] << 8) | c[0];
}

static inline unsigned int teamColor(const unsigned char *c)
{
    return (c[2] << 16) | 0x60000000 | (c[1] << 8) | c[0];
}

void uiEnterRadarHud_Metropolis(int handle)
{
    float x1, y1, x2, y2, x, y;
    int id;
    Widget *w;

    uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(0), guiGetScratchHeapBase_Metropolis(0), 0);
    D_001D8194 = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    uiSetRadarImageProviderSource_Metropolis(uiGetRadarImageProvider_Metropolis(0), guiGetScratchHeapBase_Metropolis(0), 0);
    vaCreateWidgetFrameContainer_Metropolis((void *)0x50000);
    uiEnsureFrameWidget30_Metropolis(0x50001);
    uiEnsureFrameWidget30_Metropolis(0x50002);
    uiEnsureFrameWidget30_Metropolis(0x50003);
    uiEnsureFrameWidget30_Metropolis(0x50004);
    uiEnsureFrameWidget30_Metropolis(0x50005);
    uiEnsureFrameWidget54_Metropolis(0x50006);
    uiEnsureFrameWidget54_Metropolis(0x50007);
    uiEnsureFrameWidget54_Metropolis(0x50009);
    uiEnsureFrameWidget54_Metropolis(0x5000a);
    uiEnsureFrameWidget54_Metropolis(0x5000b);
    uiEnsureFrameWidget54_Metropolis(0x5000c);
    uiEnsureFrameWidget54_Metropolis(0x5000d);
    uiEnsureFrameWidget54_Metropolis(0x5000e);
    uiEnsureFrameWidget54_Metropolis(0x5000f);
    uiEnsureFrameWidget54_Metropolis(0x50010);
    uiEnsureFrameWidget54_Metropolis(0x50011);
    uiEnsureFrameWidget54_Metropolis(0x50012);
    uiEnsureFrameWidget54_Metropolis(0x50008);
    uiEnsureFrameWidget54_Metropolis(0x50013);
    uiEnsureFrameWidget54_Metropolis(0x50014);
    uiEnsureFrameWidget54_Metropolis(0x50015);
    uiEnsureFrameWidget54_Metropolis(0x50016);
    uiEnsureFrameWidget54_Metropolis(0x50017);
    uiEnsureFrameWidget54_Metropolis(0x50018);
    uiEnsureFrameWidget54_Metropolis(0x50019);
    uiEnsureFrameWidget54_Metropolis(0x5001a);
    uiEnsureFrameWidget54_Metropolis(0x5001b);
    uiEnsureFrameWidget54_Metropolis(0x5001c);
    uiEnsureFrameWidget54_Metropolis(0x5001d);
    uiEnsureFrameWidget54_Metropolis(0x5001e);
    uiEnsureFrameWidget54_Metropolis(0x5001f);
    uiEnsureFrameWidget54_Metropolis(0x50020);
    uiEnsureFrameWidget54_Metropolis(0x50021);
    uiEnsureFrameWidget54_Metropolis(0x50022);
    uiEnsureTextWidget64_Metropolis(0x50023);
    uiEnsureTextWidget64_Metropolis(0x50024);

    vaWidgetSetPosition_Metropolis(0x50006, 0.5f, 0.52f);
    vaWidgetSetColor_Metropolis(0x50006, radarColor(D_003B7818));
    vaWidgetSetScale_Metropolis(0x50006, 0.8f, 0.7f);
    /* The provider store assumes the widget passed its type check. */
    w = findRadarWidget(0x50006);
    w->provider = uiGetRadarImageProvider_Metropolis(0);
    vaWidgetSetTexture_Metropolis(0x50006, 1);
    vaWidgetSetText_Metropolis(0x50023, vaUiMsgStringFunc_Metropolis(4773));
    vaWidgetSetText_Metropolis(0x50024, vaUiMsgStringFunc_Metropolis(4774));
    vaWidgetSetColor_Metropolis(0x50023, 0x8066CCFF);
    vaWidgetSetColor_Metropolis(0x50024, 0x8066CCFF);
    vaWidgetSetPosition_Metropolis(0x50023, 0.5f, 0.9f);
    vaWidgetSetPosition_Metropolis(0x50024, 0.5f, 0.14f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50023, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50024, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50023, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50024, 64, 1);

    vaWidgetSetPosition_Metropolis(0x50007, 0.0f, 0.0f);
    vaWidgetSetColor_Metropolis(0x50007, radarColor(D_003B7808));
    vaWidgetSetScale_Metropolis(0x50007, 0.075f, 0.093f);
    vaWidgetSetTexture_Metropolis(0x50007, 0xED1C);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50007, 1, 1);
    vaWidgetSetPosition_Metropolis(0x50008, 0.0f, 0.0f);
    vaWidgetSetColor_Metropolis(0x50008, radarColor(D_003B7810));
    vaWidgetSetScale_Metropolis(0x50008, 0.05f, 0.062000003f);
    vaWidgetSetTexture_Metropolis(0x50008, 0xED1C);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50008, 1, 1);

    uiTryResolveRadarMobyPosition_Metropolis(D_0034F2E0.data->bases[0], &x1, &y1);
    vaWidgetSetPosition_Metropolis(0x50009, x1, y1);
    vaWidgetSetScale_Metropolis(0x50009, 0.05f, 0.062000003f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50009, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50009, 64, 1);
    vaWidgetSetDropShadowOffset_Metropolis(0x50009, 0.002f, 0.002f);
    vaWidgetSetAlignmentFlags_Metropolis(0x50009, 3, 3);
    vaWidgetSetTexture_Metropolis(0x50009, 0xED33);
    vaWidgetSetRotation_Metropolis(0x50009, uiRadarGetMobyIndexMapRotation_Metropolis(D_0034F2E0.data->bases[0]));
    if (!D_0034F2E0.data->teams[0])
        vaWidgetSetColor_Metropolis(0x50009, teamColor(D_003B77F0));
    else
        vaWidgetSetColor_Metropolis(0x50009, teamColor(D_003B77F8));

    uiTryResolveRadarMobyPosition_Metropolis(D_0034F2E0.data->bases[1], &x2, &y2);
    vaWidgetSetPosition_Metropolis(0x5000a, x2, y2);
    vaWidgetSetScale_Metropolis(0x5000a, 0.05f, 0.062000003f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x5000a, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x5000a, 64, 1);
    vaWidgetSetDropShadowOffset_Metropolis(0x5000a, 0.002f, 0.002f);
    vaWidgetSetAlignmentFlags_Metropolis(0x5000a, 3, 3);
    vaWidgetSetTexture_Metropolis(0x5000a, 0xED33);
    vaWidgetSetRotation_Metropolis(0x5000a, uiRadarGetMobyIndexMapRotation_Metropolis(D_0034F2E0.data->bases[1]));
    /* Retail sets an initial color before checking the second team. */
    vaWidgetSetColor_Metropolis(0x5000a, teamColor(D_003B77F8));
    if (!D_0034F2E0.data->teams[1])
        vaWidgetSetColor_Metropolis(0x5000a, teamColor(D_003B77F0));
    else
        vaWidgetSetColor_Metropolis(0x5000a, teamColor(D_003B77F8));

    for (id = 0x5000B; id <= 0x50012; id++) {
        if (uiTryResolveRadarMobyPosition_Metropolis(D_0034F2E0.data->markers[id - 0x5000B], &x, &y)) {
            vaWidgetSetPosition_Metropolis(id, x, y);
            vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 1);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        }
        vaWidgetSetScale_Metropolis(id, 0.05f, 0.062000003f);
        vaWidgetSetAlignmentFlags_Metropolis(id, 3, 3);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetDropShadowOffset_Metropolis(id, 0.002f, 0.002f);
        vaWidgetSetTexture_Metropolis(id, 0xED34);
    }
    for (id = 0x5001B; id <= 0x50022; id++) {
        vaWidgetSetScale_Metropolis(id, 0.05f, 0.062000003f);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetDropShadowOffset_Metropolis(id, 0.002f, 0.002f);
        vaWidgetSetAlignmentFlags_Metropolis(id, 3, 3);
        vaWidgetSetTexture_Metropolis(id, 0xED36);
    }
    for (id = 0x50013; id <= 0x5001A; id++) {
        vaWidgetSetScale_Metropolis(id, 0.035f, 0.0434f);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetDropShadowOffset_Metropolis(id, 0.002f, 0.002f);
        vaWidgetSetAlignmentFlags_Metropolis(id, 3, 3);
        vaWidgetSetTexture_Metropolis(id, 0xED35);
    }

    vaAddFrameToContainer_Metropolis(0x50001, 0x50006);
    vaAddFrameToContainer_Metropolis(0x50001, 0x50007);
    vaAddFrameToContainer_Metropolis(0x50001, 0x50008);
    vaAddFrameToContainer_Metropolis(0x50001, 0x50009);
    vaAddFrameToContainer_Metropolis(0x50001, 0x5000A);
    for (id = 0x5000B; id <= 0x50012; id++)
        vaAddFrameToContainer_Metropolis(0x50002, id);
    for (id = 0x5001B; id <= 0x50022; id++)
        vaAddFrameToContainer_Metropolis(0x50003, id);
    for (id = 0x50013; id <= 0x5001A; id++)
        vaAddFrameToContainer_Metropolis(0x50004, id);
    vaAddFrameToContainer_Metropolis(0x50005, 0x50023);
    vaAddFrameToContainer_Metropolis(0x50005, 0x50024);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50001);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50002);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50003);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50004);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50005);
    vaSetLayerInActiveGroup_Metropolis(23, 0x50000);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiHideRadarHud_Metropolis(-1);
    uiMenuLifecycleNoop_Metropolis(0);
}
