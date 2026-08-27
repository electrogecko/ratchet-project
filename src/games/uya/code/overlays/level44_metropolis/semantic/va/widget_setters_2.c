/* The widget property-setter family, part two (Task 13, semantic reconstruction --
 * not linked).
 *
 * Shares the preamble, the uniform `(widget, ...)` handler call and the register-marshalling
 * rule documented at the top of `widget_setters.c`. Only the per-function differences are
 * noted here.
 */
#include "uya_overlay_types.h"

extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int widgetId);
extern void *uiFindPropertyHandler3Slot5d_Metropolis(void *table, unsigned int tag);
extern void *uiPropertyTableFindOrInsertPositionSetHandler_Metropolis(void *table,
                                                                     unsigned int tag);
extern void *uiPropertyTableFindOrInsertPositionGetHandler_Metropolis(void *table,
                                                                     unsigned int tag);
extern void *uiPropertyTableFindOrInsertPackedFlagSetHandler_Metropolis(void *table,
                                                                       unsigned int tag);
extern void *uiPropertyTableFindOrInsertAlignmentGetHandler_Metropolis(void *table,
                                                                      unsigned int tag);
extern void *uiPropertyTableFindOrInsertFrameTextureSetHandler_Metropolis(void *table,
                                                                         unsigned int tag);

extern unsigned char vaEngine_Metropolis[];
extern int g_uiEngineInited;            /* 0x2493d4 */
extern void *g_frameWidgetTypeTag;      /* 0x245d88 */

#define WIDGET_VTABLE 0x08
#define VT_TYPE_CHECK 0x10
#define VT_GET_TAG    0x0C

static void *findTypedWidget(int widgetId, void *typeTag)
{
    void *engine = vaEngine_Metropolis;
    void *widget;

    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    widget = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(widget, widgetId);

    if (widget == 0
        || (*(int (**)(void *, void *))(*(unsigned char **)((unsigned char *)widget
                                                            + WIDGET_VTABLE)
                                        + VT_TYPE_CHECK))(widget, typeTag) == 0) {
        return 0;
    }
    return widget;
}

static unsigned int widgetTypeTag(void *widget)
{
    return (*(unsigned int (**)(void *))(*(unsigned char **)((unsigned char *)widget
                                                            + WIDGET_VTABLE)
                                         + VT_GET_TAG))(widget);
}

/* vaWidgetSetPosition  57 instructions
 * contract : (int widgetId, float x, float y) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two floats in `$f12`/`$f13`, saved to `$f21`/`$f20` across the lookups and restored before
 * the call. `vaCreateWidgetText` passes only an x, so the y comes through as whatever `$f13`
 * happened to hold -- a caller that means to set only x must still supply both.
 */
int vaWidgetSetPosition_Metropolis(int widgetId, float x, float y)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float, float))
        uiPropertyTableFindOrInsertPositionSetHandler_Metropolis((void *)0x2F6668,
                                                                 widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, x, y);
}

/* vaWidgetGetSize  57 instructions
 * contract : (int widgetId, void *outWidth, void *outHeight) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE ONLY GETTER IN THE FAMILY THAT WRITES THROUGH POINTERS
 *
 * Two out-parameters in `$5`/`$6`, forwarded straight through. A widget that fails the type
 * check leaves both untouched, so the caller must initialise them or check the return.
 */
int vaWidgetGetSize_Metropolis(int widgetId, void *outWidth, void *outHeight)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, void *, void *);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, void *, void *))
        uiPropertyTableFindOrInsertPositionGetHandler_Metropolis((void *)0x2F66B0,
                                                                 widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, outWidth, outHeight);
}

/* vaWidgetSetFrameId  57 instructions
 * contract : (int widgetId, float a, float b) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the name says "frame id" but the value is two floats, not an integer id
 *
 * Ghidra declares `(int frameId, int widgetId)` and drops both `$f12` and `$f13`. The
 * assembly saves them to `$f21`/`$f20` at entry and restores them around the `jalr`, exactly
 * as `vaWidgetSetPosition` does -- so this is a two-float property whatever it is called.
 */
int vaWidgetSetFrameId_Metropolis(int widgetId, float a, float b)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float, float))uiFindPropertyHandler3Slot5d_Metropolis(
        (void *)0x249460, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, a, b);
}

/* vaWidgetSetDropShadowOffset  57 instructions
 * contract : (int widgetId, float dx, float dy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two floats, and it shares the **position** set handler with `vaWidgetSetPosition` and
 * `vaWidgetSetScale` -- three distinct properties dispatched through one helper against three
 * different tables (`0x2f6668`, `0x2f6818`, `0x2f66f8`). The helper name describes the entry
 * shape, not the property.
 *
 * `vaCreateWidgetDropShadowText` calls this with **no float arguments at all**, so the offset
 * it applies is whatever was left in `$f12`/`$f13`.
 */
int vaWidgetSetDropShadowOffset_Metropolis(int widgetId, float dx, float dy)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float, float))
        uiPropertyTableFindOrInsertPositionSetHandler_Metropolis((void *)0x2F6818,
                                                                 widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, dx, dy);
}

/* vaWidgetSetScale  57 instructions
 * contract : (int widgetId, float sx, float sy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two floats through the position set handler. `vaCreateWidgetText` supplies only one.
 */
int vaWidgetSetScale_Metropolis(int widgetId, float sx, float sy)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float, float))
        uiPropertyTableFindOrInsertPositionSetHandler_Metropolis((void *)0x2F66F8,
                                                                 widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, sx, sy);
}

/* vaWidgetSetFrameContainerFlags  57 instructions
 * contract : (int widgetId, int mask, int enabled) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two integers in `$5`/`$6`. `vaCreateWidgetDropShadowText` calls it with mask `0x40` -- the
 * same bit `vaWidgetSetLocalFlag40` sets through a different path.
 */
int vaWidgetSetFrameContainerFlags_Metropolis(int widgetId, int mask, int enabled)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, int, int);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, int, int))
        uiPropertyTableFindOrInsertPackedFlagSetHandler_Metropolis((void *)0x2F6AA0,
                                                                   widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, mask, enabled);
}

/* vaWidgetSetAlignmentFlags  57 instructions
 * contract : (int widgetId, int horizontal, int vertical) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same packed-flag set handler as the container flags above, against table `0x2f6b30`.
 */
int vaWidgetSetAlignmentFlags_Metropolis(int widgetId, int horizontal, int vertical)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, int, int);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, int, int))
        uiPropertyTableFindOrInsertPackedFlagSetHandler_Metropolis((void *)0x2F6B30,
                                                                   widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, horizontal, vertical);
}

/* vaWidgetGetAlignmentFlags  57 instructions
 * contract : (int widgetId, void *outHorizontal, void *outVertical) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The read counterpart of the setter above, through a dedicated alignment *get* helper --
 * whereas `vaWidgetGetSize` reuses the position get helper. Two getters, two conventions.
 */
int vaWidgetGetAlignmentFlags_Metropolis(int widgetId, void *outHorizontal,
                                         void *outVertical)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, void *, void *);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, void *, void *))
        uiPropertyTableFindOrInsertAlignmentGetHandler_Metropolis((void *)0x2F6B78,
                                                                  widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, outHorizontal, outVertical);
}

/* vaWidgetSetFrameTexture  57 instructions
 * contract : (int widgetId, void *textureProvider, int frameId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A pointer and an int in `$5`/`$6`, through a dedicated frame-texture set helper. Distinct
 * from `vaWidgetSetFrameTextureHandle`, which takes a single float against a different table.
 */
int vaWidgetSetFrameTexture_Metropolis(int widgetId, void *textureProvider, int frameId)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, void *, int);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, void *, int))
        uiPropertyTableFindOrInsertFrameTextureSetHandler_Metropolis(
            (void *)0x2F6BC0, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, textureProvider, frameId);
}
