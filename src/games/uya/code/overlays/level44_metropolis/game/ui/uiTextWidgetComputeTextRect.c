typedef struct {
    float left, top, right, bottom;
} Rect;

typedef struct {
    char pad[16];
    float x, y, width, height, shadowX, shadowY;
    char gap[20];
    char *text;
    int unused[2];
    float fitWidth, fitHeight;
    int unused2[2], font;
    float sx, sy;
} Widget;

extern float D_00245DB8, D_00245DD0;
extern void vaFontSet_Metropolis(int);
extern int fontGetTextWidthScaled_Metropolis(char *, int, float);
extern void uiWidgetGetAlignmentBits_Metropolis(Widget *, int *, int *);
extern int uiTextWidgetHasLocalFlag_Metropolis(Widget *, int);
extern float fontComputeFitScale_Metropolis(char *, int, int, float);
extern int uiWidgetHasPackedFlag_Metropolis(Widget *, int);
extern void uiGetNormalizedScreenScale_Metropolis(float *, float *);
extern void *func_11D534(void *, int, int);

void uiTextWidgetComputeTextRect_Metropolis(Widget *widget, Rect *parent, Rect *out, int align)
{
    float x, y;
    register float h __asm__("$f20");
    float dy, dx;
    register float width __asm__("$f23");
    float w;
    Rect shadow;

    switch (widget->font) {
    case 1:
        vaFontSet_Metropolis(1);
        break;
    case 2:
        vaFontSet_Metropolis(0);
        break;
    case 0:
    default:
        vaFontSet_Metropolis(0);
        break;
    }

    if (widget->text) {
        register float measured __asm__("$f1") =
            fontGetTextWidthScaled_Metropolis(widget->text, -1, 1.f);
        register float scale __asm__("$f0") = D_00245DB8;

        width = measured / scale;
    } else {
        width = 0.f;
    }

    w = h = 2.f;
    dx = dy = 0.f;
    if (align) {
        int horizontal = 0, vertical = 0;

        uiWidgetGetAlignmentBits_Metropolis(widget, &horizontal, &vertical);
        if (horizontal != 3) {
            if (horizontal != 1)
                w = -2.f;
            dx = 1.f;
        }
        if (vertical != 3) {
            h = 2.f;
            if (vertical == 2)
                h = -2.f;
            dy = 1.f;
        }
    }

    widget->sx = widget->width;
    widget->sy = widget->height;
    if (uiTextWidgetHasLocalFlag_Metropolis(widget, 1)) {
        float f = widget->text
            ? fontComputeFitScale_Metropolis(widget->text, -1,
                                             (int)(widget->fitWidth * D_00245DB8), widget->fitHeight)
            : 0.f;

        widget->sx *= f;
        widget->sy *= f;
    }
    if (uiWidgetHasPackedFlag_Metropolis(widget, 8192)) {
        float k, l;

        l = k = 0.f;
        uiGetNormalizedScreenScale_Metropolis(&k, &l);
        widget->sx *= k;
        widget->sy *= l;
    }

    x = widget->sx * width / w;
    y = widget->sy * D_00245DD0 / h;
    out->left = widget->x - x + x * dx;
    out->top = widget->y - y + y * dy;
    out->right = widget->x + x + x * dx;
    out->bottom = widget->y + y + y * dy;

    /* The full-screen parent skips both remapping and shadow expansion. */
    if (parent->left == 0.f && parent->right == 1.f && parent->top == 0.f && parent->bottom == 1.f)
        return;
    {
        register float left __asm__("$f0") = out->left, top = out->top;
        float right = out->right;
        register float bottom __asm__("$f4") = out->bottom;

        register float span __asm__("$f1") = parent->right - parent->left;
        out->left = span * left + parent->left;
        span = out->left - left;
        {
            float py = parent->top, bottomEdge = parent->bottom;
            out->right = right + span;
            out->top = (bottomEdge - py) * top + py;
        }
        out->bottom = bottom + (out->top - top);
    }

    if (uiWidgetHasPackedFlag_Metropolis(widget, 64)) {
        float sx = widget->shadowX, sy = widget->shadowY;

        func_11D534(&shadow, 0, 16);
        shadow = *out;
        shadow.left += sx;
        shadow.right += sx;
        shadow.top += sy;
        shadow.bottom += sy;
        out->left = shadow.left < out->left ? shadow.left : out->left;
        out->right = out->right < shadow.right ? shadow.right : out->right;
        out->bottom = out->bottom < shadow.bottom ? shadow.bottom : out->bottom;
        out->top = shadow.top < out->top ? shadow.top : out->top;
    }
}
