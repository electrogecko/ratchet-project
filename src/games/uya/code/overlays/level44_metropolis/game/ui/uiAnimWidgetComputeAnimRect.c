// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef struct Widget Widget;
struct Widget {
    int pad[2];
    void (**methods)(Widget *, void *, float *, int);
    int flags;
    float x, y, w, h;
    char rest[24];
    int color;
    float frame;
    int id;
    void *resource;
};

extern float D_00245DB8, D_00245DBC;
extern void uiWidgetGetAlignmentBits_Metropolis(void *, int *, int *);
extern int uiWidgetHasPackedFlag_Metropolis(void *, int);
extern void *guiFindWidgetAnimResource_Metropolis(void *, int);
extern void guiMeasureAnimBounds_Metropolis(void *, float *, float *, float, float, float);

void uiAnimWidgetComputeAnimRect_Metropolis(Widget *widget, float *rect, float *out)
{
    int hAlign = 0, vAlign = 0;
    float w, h;
    float sy, y, x, sx;
    register float dy __asm__("$f25");
    float dx;

    uiWidgetGetAlignmentBits_Metropolis(widget, &hAlign, &vAlign);
    x = widget->x;
    y = widget->y;
    x = (rect[2] - rect[0]) * x + rect[0];
    y = (rect[3] - rect[1]) * y + rect[1];
    w = 1.f;
    dx = dy = 2.f;
    h = 1.f;
    sx = sy = 0.f;

    if (uiWidgetHasPackedFlag_Metropolis(widget, 256)) {
        out[0] = 0.f;
        out[3] = 1.f;
        out[2] = 1.f;
        out[1] = 0.f;
        return;
    }

    /* Keep the common half-extent divisor available in f25. */
    __asm__ ("" : "+f"(dy));
    if (hAlign != 3) {
        sx = -1.0f;
        if (hAlign == 1)
            sx = 1.0f;
        dx = dy;
    }
    if (vAlign != 3) {
        if (vAlign == 2) {
            dy = 2.0f;
            sy = -1.0f;
        } else {
            dy = 2.0f;
            sy = 1.0f;
        }
    }

    guiMeasureAnimBounds_Metropolis(
        guiFindWidgetAnimResource_Metropolis(widget->resource, widget->id),
        &w, &h, widget->w, widget->h, widget->frame);
    {
        register float width __asm__("$f0") = D_00245DB8;
        register float height __asm__("$f1") = D_00245DBC;

        w /= width;
        h /= height;
    }

    {
        float left = x - w / dx + sx * w / dx;
        float top = y - h / dy + sy * h / dy;

        out[0] = left;
        out[1] = top;
        out[2] = left + w;
        out[3] = top + h;
    }
}
