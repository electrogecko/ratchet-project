#ifndef METROPOLIS_WIDGET_RECT_H
#define METROPOLIS_WIDGET_RECT_H

typedef struct {
    float left, top, right, bottom;
} Rect;

typedef struct {
    unsigned char reserved[16];
    float x, y, width, height, shadowX, shadowY;
} Widget;

extern void uiWidgetGetAlignmentBits_Metropolis(Widget *, int *, int *);
extern int uiWidgetHasPackedFlag_Metropolis(Widget *, int);
extern void *func_11D534(void *, int, int);

static __inline__ void computeWidgetRectInternal(Widget *widget, Rect *parent, Rect *out,
                                                    int align, int reverseX)
{
    float w = 2.0f, h = 2.0f;
    float dx = 0.0f, dy = 0.0f;
    register float parentHeight __asm__("$f0");
    register float parentWidth __asm__("$f1");
    register float verticalExtent __asm__("$f0");
    register float yOffset __asm__("$f1");
    float horizontalExtent;
    float leftEdge;
    float xOffset;
    float top;
    float left;
    float x;
    float y;

    if (align) {
        int horizontal = 0, vertical = 0;

        uiWidgetGetAlignmentBits_Metropolis(widget, &horizontal, &vertical);
        if (horizontal != 3) {
            if (horizontal == 1) {
                dx = 1.0f;
                w = 2.0f;
            } else {
                dx = -1.0f;
                w = 2.0f;
            }
        }
        if (vertical != 3) {
            if (vertical == 2) {
                h = 2.0f;
                dy = -1.0f;
            } else {
                h = 2.0f;
                dy = 1.0f;
            }
        }
    }

    /* Map normalized coordinates into the parent bounds. */
    left = parent->left;
    top = parent->top;
    parentWidth = parent->right - left;
    parentHeight = parent->bottom - top;
    x = widget->x;
    y = widget->y;
    parentWidth *= x;
    parentHeight *= y;
    x = parentWidth + left;
    y = parentHeight + top;

    /* Position each edge relative to its alignment anchor. */
    /* The base widget measures from the opposite horizontal edge. */
    if (reverseX) {
        leftEdge = x - widget->width * ((dx + 1.0f) / w);
    } else {
        horizontalExtent = widget->width;
        xOffset = dx * horizontalExtent;
        horizontalExtent /= w;
        xOffset /= w;
        leftEdge = x - horizontalExtent;
        leftEdge += xOffset;
    }
    out->left = leftEdge;

    /* Reuse the two span registers for vertical extent and offset. */
    verticalExtent = widget->height;
    yOffset = dy * verticalExtent;
    verticalExtent /= h;
    yOffset /= h;
    out->top = y - verticalExtent + yOffset;
    out->right = leftEdge + widget->width;
    out->bottom = out->top + widget->height;

    /* Include the shadow in the measured rectangle. */
    if (uiWidgetHasPackedFlag_Metropolis(widget, 64)) {
        Rect shadow;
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

static __inline__ void computeWidgetRect(Widget *widget, Rect *parent, Rect *out, int align)
{
    computeWidgetRectInternal(widget, parent, out, align, 0);
}

#endif
