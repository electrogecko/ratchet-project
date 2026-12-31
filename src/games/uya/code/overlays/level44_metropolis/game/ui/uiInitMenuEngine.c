// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    int reserved;
    void *sub;
} Engine;

extern Engine D_002493D0[];
extern unsigned char D_00293740[];
extern unsigned char D_00293340[];
extern int D_0024145C;
extern unsigned char D_001A4854[];
extern void guiSetWideScaleFlag_Metropolis(int flag);
extern void uiInitWidgetPropertyHandlers_Metropolis(void);
extern void uiInitDefaultScreenMetrics_Metropolis(int mode);
extern Engine *uiInitEngineState_Metropolis(void);
extern int *uiGetPlayerGroupHandle_Metropolis(int index);
extern int uiInitGroupHandle_Metropolis(int *group, unsigned index);
extern int uiRegisterEngineGroupHandle_Metropolis(Engine *engine, unsigned index, int *group);
extern void *uiGetSharedHudImageProvider_Metropolis(void);
extern void *uiGetPlayerHudImageProvider_Metropolis(int player);
extern void *uiGetStaticHudImageProvider_Metropolis(void);
extern void *uiGetRadarImageProvider_Metropolis(int index);
extern int uiRegisterProviderSlot_Metropolis(Engine *engine, unsigned index, void *provider);
extern int uiCreateEngineGroupBuffer_Metropolis(Engine *engine, int index, int size, void *buffer, int count);
extern int uiSetEngineCurrentGroupIndex_Metropolis(Engine *engine, int index);
extern void uiEnterGameplayHudGroups_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0[0].sub)
        return D_002493D0;
    return uiInitEngineState_Metropolis();
}

int uiInitMenuEngine_Metropolis(void)
{
    int success = 1;
    int i;
    Engine *engine;

    guiSetWideScaleFlag_Metropolis(1);
    uiInitWidgetPropertyHandlers_Metropolis();
    uiInitDefaultScreenMetrics_Metropolis(0);
    uiInitEngineState_Metropolis();
    engine = current();

    for (i = 0; i < 5; i++) {
        uiInitGroupHandle_Metropolis(uiGetPlayerGroupHandle_Metropolis(i), i);
        uiRegisterEngineGroupHandle_Metropolis(engine, i, uiGetPlayerGroupHandle_Metropolis(i));
    }

    uiRegisterProviderSlot_Metropolis(engine, 0, uiGetSharedHudImageProvider_Metropolis());
    uiRegisterProviderSlot_Metropolis(engine, 1, uiGetPlayerHudImageProvider_Metropolis(0));
    uiRegisterProviderSlot_Metropolis(engine, 2, uiGetPlayerHudImageProvider_Metropolis(1));
    uiRegisterProviderSlot_Metropolis(engine, 3, uiGetPlayerHudImageProvider_Metropolis(2));
    uiRegisterProviderSlot_Metropolis(engine, 4, uiGetPlayerHudImageProvider_Metropolis(3));
    uiRegisterProviderSlot_Metropolis(engine, 5, uiGetStaticHudImageProvider_Metropolis());

    /* Slots seven through nine all request radar provider one. */
    uiRegisterProviderSlot_Metropolis(engine, 6, uiGetRadarImageProvider_Metropolis(0));
    uiRegisterProviderSlot_Metropolis(engine, 7, uiGetRadarImageProvider_Metropolis(1));
    uiRegisterProviderSlot_Metropolis(engine, 8, uiGetRadarImageProvider_Metropolis(1));
    uiRegisterProviderSlot_Metropolis(engine, 9, uiGetRadarImageProvider_Metropolis(1));

    /* Both buffers are attempted even when the first allocation fails. */
    success = (success != 0) & (uiCreateEngineGroupBuffer_Metropolis(engine, 0, 1024, D_00293740, 16) != 0);
    success = (success != 0) & (uiCreateEngineGroupBuffer_Metropolis(engine, 1, 0x1E800, D_00293340, 100) != 0);
    uiSetEngineCurrentGroupIndex_Metropolis(engine, 0);
    if (D_0024145C != 39 && D_001A4854[0] == 39)
        uiEnterGameplayHudGroups_Metropolis();
    return success;
}
