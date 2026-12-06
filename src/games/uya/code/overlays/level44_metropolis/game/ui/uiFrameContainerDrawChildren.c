/* shelf-compile-profile: opt_stack */

typedef void (*UiComputeFn)(void *, void *, float *, int);

extern int uiFrameContainerHasLocalFlag_Metropolis(void *, unsigned int);
extern void uiWidgetAdjustRectNoop_Metropolis(void *, float *);
extern void uiSetNormalizedScissor_Metropolis(float, float, float, float);
extern void uiWidgetDispatchDraw_Metropolis(void *, void *);

void uiFrameContainerDrawChildren_Metropolis(void *w, void *drawContext)
{
    float rect[4];
    int i;
    (*(UiComputeFn *)(*(unsigned char **)((unsigned char *)w + 8) + 0x20))(w, drawContext, rect, 1);
    uiWidgetAdjustRectNoop_Metropolis(w, rect);
    if (uiFrameContainerHasLocalFlag_Metropolis(w, 1))
        uiSetNormalizedScissor_Metropolis(rect[0], rect[1], rect[2], rect[3]);
    for (i = 0; i < *(int *)(*(unsigned char **)((unsigned char *)w + 0x2c) + 0x48); ++i) {
        uiWidgetDispatchDraw_Metropolis(*(void **)(*(unsigned char **)((unsigned char *)w + 0x2c) + i * 4), drawContext);
    }
    if (uiFrameContainerHasLocalFlag_Metropolis(w, 1))
        uiSetNormalizedScissor_Metropolis(0.0f, 0.0f, 1.0f, 1.0f);
}
