// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    float left, top, right, bottom;
} Rect;

typedef struct Layout Layout;
struct Layout {
    int reserved[2];
    void (**methods)(Layout *, Rect *);
};

typedef struct {
    int children[17];
    Layout *layout;
    int count;
    int reserved;
    Rect bounds;
} Container;

typedef struct {
    unsigned char reserved[44];
    Container *data;
} Widget;

extern void uiWidgetDispatchMeasure_Metropolis(int id, Rect *rect);

int uiFrameContainerMeasureChildren_Metropolis(Widget *widget, Rect *rect)
{
    Rect inner = *rect;
    register Container *data __asm__("$6") = widget->data;
    float w = rect->right - rect->left;
    float h = rect->bottom - rect->top;
    int i;

    inner.left = w * data->bounds.left + rect->left;
    inner.top = h * data->bounds.top + rect->top;
    inner.right = w * data->bounds.right + rect->left;
    inner.bottom = h * data->bounds.bottom + rect->top;

    /* A custom layout receives the scaled bounds. The default child
     * dispatch takes the original rectangle and reloads the container. */
    if (data->layout) {
        data->layout->methods[5](data->layout, &inner);
    } else {
        for (i = 0; i < widget->data->count; ++i) {
            Container *current = widget->data;
            register int *child __asm__("$2") = (int *)(i * 4 + (unsigned int)current);
            uiWidgetDispatchMeasure_Metropolis(*child, rect);
        }
    }
    return 1;
}
