// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct Widget Widget;
struct Widget {
    int pad[2];
    void (**methods)(Widget *, void *, float *, int);
    char rest[20];
    float dx, dy;
    unsigned int shadow;
    char gap[16];
    const char *text;
    char tail[16];
    unsigned int color;
    char pad2[8];
    float sx, sy;
};

extern float D_00245DB8, D_00245DBC, D_00245DD4;
extern void uiWidgetAdjustRectNoop_Metropolis(Widget *, float *);
extern int uiWidgetHasPackedFlag_Metropolis(void *, int);
extern void vaFontPrintFunc_Metropolis(float, float, float, float, unsigned long, const char *,
                                      int, int, int, unsigned long, float, float);

static inline void printCentered(float x, float y, float sx, float sy, unsigned long color,
                                 const char *text, int enabled, unsigned long shadow,
                                 float dx, float dy, float zero)
{
    float offset = D_00245DD4 * sy;

    if (enabled)
        vaFontPrintFunc_Metropolis((int)(x * D_00245DB8), (int)((y - offset) * D_00245DBC),
                                   sx, sy, color, text, -1, 1, enabled, shadow,
                                   dx * D_00245DB8, dy * D_00245DBC);
    else
        vaFontPrintFunc_Metropolis((int)(x * D_00245DB8), (int)((y - offset) * D_00245DBC),
                                   sx, sy, color, text, -1, 1, 0, shadow, zero, zero);
}

void uiDrawTextWidget_Metropolis(Widget *widget, void *context)
{
    const char *text;
    unsigned long color;
    unsigned long shadow;
    float rect[4];
    int enabled;
    float x, y;
    register float dx __asm__("$f22");
    float dy, zero;

    if (!widget->text)
        return;
    dx = 0.0f;

    widget->methods[8](widget, context, rect, 1);
    uiWidgetAdjustRectNoop_Metropolis(widget, rect);

    zero = dx;
    dy = dx;
    enabled = 0;
    x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    y = rect[1] + (rect[3] - rect[1]) * 0.5f;

    if (uiWidgetHasPackedFlag_Metropolis(widget, 64)) {
        dx = widget->dx;
        dy = widget->dy;
        enabled = 1;
    }

    color = widget->color;
    shadow = widget->shadow;
    text = widget->text;
    printCentered(x, y, widget->sx, widget->sy, color, text, enabled, shadow, dx, dy, zero);
}
