// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct Widget Widget;
struct Widget {
    int pad[2];
    void (**methods)(Widget *, void *, float *, int);
    int flags;
    float x, y, w, h;
    char rest[24];
    int color;
    float angle;
    int id;
    void *resource;
};

extern float D_00245DA8, D_00245DAC, D_00245DB0, D_00245DB4, D_00245DB8, D_00245DBC;
extern int uiWidgetHasPackedFlag_Metropolis(void *, int);
extern void *guiFindWidgetAnimResource_Metropolis(void *, int);
extern void guiDrawAnimAtFrame_Metropolis(float *, float, float, float, float, int, float);
extern void uiWidgetAdjustRectNoop_Metropolis(void *, float *);

static inline void draw(void *resource, float x, float y, int color, float w, float h, float angle)
{
    if (resource)
        guiDrawAnimAtFrame_Metropolis(resource, (x + D_00245DB0) * D_00245DB8,
                                      (y + D_00245DB4) * D_00245DBC, w * D_00245DA8, h * D_00245DAC, color, angle);
}

void uiDrawAnimWidget_Metropolis(Widget *widget, void *context)
{
    float rect[4];
    float x, y;
    void *anim;

    if (!widget->resource)
        return;

    widget->methods[8](widget, context, rect, 1);

    if (uiWidgetHasPackedFlag_Metropolis(widget, 256)) {
        anim = guiFindWidgetAnimResource_Metropolis(widget->resource, widget->id);
        draw(anim, widget->x, widget->y, widget->color, widget->w, widget->h, widget->angle);
    } else {
        uiWidgetAdjustRectNoop_Metropolis(widget, rect);
        x = rect[0] + (rect[2] - rect[0]) * 0.5f;
        y = rect[1] + (rect[3] - rect[1]) * 0.5f;
        anim = guiFindWidgetAnimResource_Metropolis(widget->resource, widget->id);
        draw(anim, x, y, widget->color, widget->w, widget->h, widget->angle);
    }
}
