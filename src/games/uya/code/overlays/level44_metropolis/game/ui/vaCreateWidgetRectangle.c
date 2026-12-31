// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DA5F0

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready)
        return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

typedef int (*Check)(char *, int);
extern int D_001DA5F0;
extern void *uiGetEngineCurrentGroupHandle_Metropolis(Engine *);
extern char *uiFindWidgetByIdInGroup_Metropolis(void *, int);

static inline char *resolve(int id)
{
    char *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(current()), id);
    if (w && (*(Check **)(w + 8))[4](w, D_001DA5F0))
        return w;
    return 0;
}

extern int uiEnsureFrameWidget54_Metropolis(int);
extern int vaWidgetSetPosition_Metropolis(int, float, float);
extern int vaWidgetSetColor_Metropolis(int, int);
extern int vaWidgetSetScale_Metropolis(int, float, float);
extern int vaWidgetSetTexture_Metropolis(int, int);

int vaCreateWidgetRectangle_Metropolis(int id, int color, int image, float x, float y, float sx, float sy)
{
    register int ok __asm__("$18") = uiEnsureFrameWidget54_Metropolis(id);
    int first = vaWidgetSetPosition_Metropolis(id, x, y) != 0;
    int accepted;
    char *widget;

    /* Keep the creation result live through the position call. */
    __asm__ ("" : "+r"(ok));
    if (!ok)
        first = 0;
    ok = first;
    accepted = vaWidgetSetColor_Metropolis(id, color) != 0;
    ok = ok & accepted;
    accepted = vaWidgetSetScale_Metropolis(id, sx, sy) != 0;
    ok = ok & accepted;
    accepted = vaWidgetSetTexture_Metropolis(id, image) != 0;
    ok = ok & accepted;

    /* Retail assumes successful lookup. A missing or rejected widget
     * still reaches the unconditional store at offset 0x4a. */
    widget = resolve(id);
    *(short *)(widget + 74) = 0;
    return ok;
}
