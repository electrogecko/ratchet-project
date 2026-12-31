// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

typedef int (*Check)(char *, int);
extern int D_001DA560;
extern void *uiGetEngineCurrentGroupHandle_Metropolis(Engine *);
extern char *uiFindWidgetByIdInGroup_Metropolis(void *, int);

static inline char *resolve(int id)
{
    char *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(current()), id);
    if (w && (*(Check **)(w + 8))[4](w, D_001DA560)) return w;
    return 0;
}

extern void uiWidgetSetPackedFlag_Metropolis(char *, int, int);

int vaWidgetSetLocalFlag40_Metropolis(int id, int value)
{
    int result = 0;
    char *w = resolve(id);
    if (w) {
        result = 1;
        uiWidgetSetPackedFlag_Metropolis(w, 64, value);
    }
    return result;
}
