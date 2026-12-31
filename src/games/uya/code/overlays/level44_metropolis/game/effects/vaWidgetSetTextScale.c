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

typedef int (*Handler)(char *, float scale);
typedef int (*TypeId)(char *);
extern int D_00249400[8];
extern Handler uiFindPropertyHandler3Slot5e_Metropolis(int *, int);

int vaWidgetSetTextScale_Metropolis(int id, float scale)
{
    int result = 0;
    char *w = resolve(id);
    if (w) {
        int tag = (*(TypeId **)(w + 8))[3](w);
        Handler handler = uiFindPropertyHandler3Slot5e_Metropolis(D_00249400, tag);
        if (handler) result = handler(w, scale);
    }
    return result;
}
