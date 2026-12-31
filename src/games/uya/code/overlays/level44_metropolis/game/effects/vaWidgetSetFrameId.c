// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

typedef int (*Check)(char *, int);
extern int D_001DA4F8;
extern void *uiGetEngineCurrentGroupHandle_Metropolis(Engine *);
extern char *uiFindWidgetByIdInGroup_Metropolis(void *, int);

static inline char *resolve(int id)
{
    char *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(current()), id);
    if (w && (*(Check **)(w + 8))[4](w, D_001DA4F8)) return w;
    return 0;
}

typedef int (*Handler)(char *, float x, float y);
typedef int (*TypeId)(char *);
extern int D_00249460[8];
extern Handler uiFindPropertyHandler3Slot5d_Metropolis(int *, int);

int vaWidgetSetFrameId_Metropolis(int id, float x, float y)
{
    int result = 0;
    char *w = resolve(id);
    if (w) {
        int tag = (*(TypeId **)(w + 8))[3](w);
        Handler handler = uiFindPropertyHandler3Slot5d_Metropolis(D_00249460, tag);
        if (handler) result = handler(w, x, y);
    }
    return result;
}
