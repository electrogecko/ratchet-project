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
extern int D_001DA650;
extern void *uiGetEngineCurrentGroupHandle_Metropolis(Engine *);
extern char *uiFindWidgetByIdInGroup_Metropolis(void *, int);

static inline char *resolve(int id)
{
    char *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(current()), id);
    if (w && (*(Check **)(w + 8))[4](w, D_001DA650)) return w;
    return 0;
}

extern void uiTextAreaWidgetSetJustifyFlags_Metropolis(char *, int, int);

int vaTextAreaWidgetSetJustifyFlags_Metropolis(int id, int flag, int value)
{
    int result = 0;
    char *w = resolve(id);
    if (w) {
        uiTextAreaWidgetSetJustifyFlags_Metropolis(w, flag, value);
        result = 1;
    }
    return result;
}
