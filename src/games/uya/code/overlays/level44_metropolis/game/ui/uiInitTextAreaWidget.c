// shelf-compile-profile: g8_opt_stack_widgetstores_ps2eeas_g8

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready)
        return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

typedef struct Group Group;
typedef struct { int pad[2]; void *(*alloc)(Group *, int); } Ops;
struct Group { Ops *ops; };

typedef struct {
    int a, b, c, d, e, f;
    short g, h;
    int i;
    char j, reserved;
    short k;
    float sx, sy;
    int l, m, color, shadow;
    float x, y;
    int flags;
    short pad;
    char size, unknown[11];
    short timer;
    char extra, scroll, active, end;
} TextArea;

typedef struct {
    int pad[2];
    void *vtable;
    int reserved[8];
    TextArea *inner;
    char dirty;
    int position;
} Widget;

extern int D_00245EE8[1];
extern void *uiInitBaseWidget_Metropolis(void *);
extern Group *uiGetEngineGroupHandle_Metropolis(Engine *, int);
extern void *cppPlacementNewReturnBlock_Metropolis(int, void *);
extern void uiTextAreaWidgetSetColor_Metropolis(Widget *, int);
extern void uiTextAreaWidgetSetScrollOffset_Metropolis(Widget *, int, float, float);
extern int uiTextAreaWidgetSetJustifyFlags_Metropolis(Widget *, int, int);
extern void uiTextAreaWidgetSetDropShadowOffset_Metropolis(Widget *, float);
extern void uiTextAreaWidgetSetFont_Metropolis(Widget *, char);
extern void uiTextAreaWidgetSetSmallStep_Metropolis(Widget *, float);
extern void uiTextAreaWidgetSetCurrentLine_Metropolis(Widget *, short);
extern void uiTextAreaWidgetSetMaxLine_Metropolis(Widget *, short);
extern void uiTextAreaWidgetSetLocalFlag_Metropolis(Widget *, int, int);

Widget *uiInitTextAreaWidget_Metropolis(Widget *widget)
{
    Group *g;

    uiInitBaseWidget_Metropolis(widget);
    widget->vtable = D_00245EE8;
    widget->inner = 0;
    g = uiGetEngineGroupHandle_Metropolis(current(), 1);
    widget->dirty = 0;
    widget->position = 0;

    if (g) {
        TextArea *p = cppPlacementNewReturnBlock_Metropolis(
            sizeof(TextArea), g->ops->alloc(g, sizeof(TextArea)));
        register int size __asm__("$7") = 16;

        p->a = 0;
        p->b = 0;
        p->sy = 1.0f;
        p->size = size;
        p->color = 0x80808080;
        p->shadow = 0x80808080;
        p->h = -1;
        p->x = 0.0f;
        p->y = 0.0f;
        p->flags = 0;
        widget->inner = p;
        p->sx = 1.0f;
        p->e = 0;
        p->f = 0;
        p->g = 0;
        p->i = 0;
        p->j = 0;
        p->k = 0;
        p->l = 0;
        p->m = 0;
        p->c = 0;
        p->d = 0;

        uiTextAreaWidgetSetColor_Metropolis(widget, 0x80808080);
        uiTextAreaWidgetSetScrollOffset_Metropolis(widget, 1, 0.0f, 0.0f);
        uiTextAreaWidgetSetJustifyFlags_Metropolis(widget, 0, 0);
        uiTextAreaWidgetSetDropShadowOffset_Metropolis(widget, 0.03846f);
        uiTextAreaWidgetSetFont_Metropolis(widget, 2);
        uiTextAreaWidgetSetSmallStep_Metropolis(widget, 0.0005f);
        uiTextAreaWidgetSetCurrentLine_Metropolis(widget, 0);
        uiTextAreaWidgetSetMaxLine_Metropolis(widget, 0);
        widget->inner->timer = 0;
        widget->inner->scroll = 0;
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 4, 0);
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 8, 0);
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 16, 0);
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 64, 1);
        widget->inner->active = 0;
    }
    return widget;
}
