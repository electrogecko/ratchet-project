/* The widget property-setter family (Task 13, semantic reconstruction -- not linked).
 *
 * ## EIGHTEEN FUNCTIONS SHARING ONE 24-INSTRUCTION PREAMBLE
 *
 * Every function in this file and in `widget_setters_2.c` opens with the same sequence:
 *
 *     engine = vaEngine_Metropolis;
 *     if (!g_uiEngineInited) engine = uiInitEngineState();
 *     w = uiFindWidgetByIdInGroup(uiGetEngineCurrentGroupHandle(engine), id);
 *     if (!w || !w->vtable[0x10](w, <type tag>)) w = 0;
 *
 * and then differs in three ways: which type tag it checks, which property table it consults,
 * and which lookup helper it uses. Those three columns are the entire content.
 *
 * ## THE HANDLER CALL IS UNIFORM: `(widget, ...)` -- ALWAYS
 *
 * Every one of them marshals `$4 = widget` and forwards its own value alongside. The
 * variation is only in *where* the value lives:
 *
 * | value shape | registers | functions |
 * |---|---|---|
 * | one float | `$f12` | SetTextScale, SetRotation, SetFrameTextureHandle |
 * | two floats | `$f12`, `$f13` | SetPosition, SetScale, SetDropShadowOffset, SetFrameId |
 * | one int/pointer | `$5` | SetText, SetColor, SetTexture, SetTextFontMode |
 * | two ints | `$5`, `$6` | SetFrameContainerFlags, SetAlignmentFlags |
 *
 * **Ghidra's export makes this look inconsistent and it is not.** For the float cases it
 * renders the call as `(*handler)(param_1, widget)` because it attributes `$f12` to the first
 * *declared* parameter -- but the emitted code sets `$4 = widget` and leaves the float in
 * `$f12`. There is no reordering and no dropped argument anywhere in the family.
 *
 * This is the float-argument register rule from `weapon/reward_child_effects.c` seen from the
 * other side: ints and floats are assigned to `$4..` and `$f12..` **independently**, in their
 * own order of appearance. It is only when the float arguments outnumber the FP registers
 * allotted that they spill into `$t0`-`$t3`.
 *
 * ## The last two bypass the property table entirely
 *
 * `FrameContainerSetLocalFlag` and `TextAreaSetJustifyFlags` call a `ui*` function directly
 * and return `widget != 0` rather than the handler's result -- so they report *found*, not
 * *applied*, where the rest report *applied*.
 */
#include "uya_overlay_types.h"

extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int widgetId);
extern void *uiFindPropertyHandler3Slot5e_Metropolis(void *table, unsigned int tag);
extern void *uiFindPropertyHandler3Slot67_Metropolis(void *table, unsigned int tag);
extern void *uiPropertyTableFindOrInsertTextureHandleSetHandler_Metropolis(void *table,
                                                                          unsigned int tag);
extern void *uiPropertyTableFindOrInsertTextSetHandler_Metropolis(void *table,
                                                                  unsigned int tag);
extern void *uiPropertyTableFindOrInsertColorSetHandler_Metropolis(void *table,
                                                                   unsigned int tag);
extern void uiFrameContainerSetLocalFlag_Metropolis(void *widget, unsigned char mask,
                                                    int enabled);
extern void uiTextAreaWidgetSetJustifyFlags_Metropolis(void *widget, int h, int v);

extern unsigned char vaEngine_Metropolis[];
extern int g_uiEngineInited;            /* 0x2493d4 */
extern void *g_frameWidgetTypeTag;      /* 0x245d88 */
extern void *g_containerTypeTag;        /* 0x245e20 */
extern void *g_textAreaTypeTag;         /* 0x245ee0 */

#define WIDGET_VTABLE   0x08
#define VT_TYPE_CHECK   0x10
#define VT_GET_TAG      0x0C

/* Resolves a widget by id in the current group and type-checks it. Written out inline in
 * each function below -- this helper does not exist in the original. */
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

/* vaWidgetSetTextScale  53 instructions
 * contract : (int widgetId, float scale) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
int vaWidgetSetTextScale_Metropolis(int widgetId, float scale)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float))uiFindPropertyHandler3Slot5e_Metropolis(
        (void *)0x249400, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, scale);
}

/* vaWidgetSetRotation  53 instructions
 * contract : (int widgetId, float rotation) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Consults the *texture-handle* table despite setting a rotation -- the lookup helper's name
 * reflects the table's entry shape, not what the property means.
 */
int vaWidgetSetRotation_Metropolis(int widgetId, float rotation)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float))
        uiPropertyTableFindOrInsertTextureHandleSetHandler_Metropolis(
            (void *)0x2F6C50, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, rotation);
}

/* vaWidgetSetFrameTextureHandle  53 instructions
 * contract : (int widgetId, float handleValue) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The value is a **float in `$f12`**. Ghidra drops it from the signature and names `$4`
 * "textureHandle", which makes the function look as though it discards its argument. The
 * assembly (`mov.s $f20, $f12` at entry, `mov.s $f12, $f20` before the `jalr`) is decisive.
 */
int vaWidgetSetFrameTextureHandle_Metropolis(int widgetId, float handleValue)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, float);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, float))
        uiPropertyTableFindOrInsertTextureHandleSetHandler_Metropolis(
            (void *)0x2F6A58, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, handleValue);
}

/* vaWidgetSetText  53 instructions
 * contract : (int widgetId, void *text) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
int vaWidgetSetText_Metropolis(int widgetId, void *text)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, void *);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, void *))uiPropertyTableFindOrInsertTextSetHandler_Metropolis(
        (void *)0x2F6740, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, text);
}

/* vaWidgetSetColor  53 instructions
 * contract : (int widgetId, unsigned int color) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
int vaWidgetSetColor_Metropolis(int widgetId, unsigned int color)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, unsigned int);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, unsigned int))
        uiPropertyTableFindOrInsertColorSetHandler_Metropolis((void *)0x2F67D0,
                                                              widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, color);
}

/* vaWidgetSetTexture  53 instructions
 * contract : (int widgetId, unsigned int texture) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
int vaWidgetSetTexture_Metropolis(int widgetId, unsigned int texture)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, unsigned int);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, unsigned int))
        uiPropertyTableFindOrInsertColorSetHandler_Metropolis((void *)0x2F68F0,
                                                              widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, texture);
}

/* vaWidgetSetTextFontMode  53 instructions
 * contract : (int widgetId, int fontMode) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
int vaWidgetSetTextFontMode_Metropolis(int widgetId, int fontMode)
{
    void *widget = findTypedWidget(widgetId, g_frameWidgetTypeTag);
    int (*handler)(void *, int);

    if (widget == 0) {
        return 0;
    }
    handler = (int (*)(void *, int))uiFindPropertyHandler3Slot67_Metropolis(
        (void *)0x249480, widgetTypeTag(widget));
    if (handler == 0) {
        return 0;
    }
    return (*handler)(widget, fontMode);
}

/* vaFrameContainerSetLocalFlag  46 instructions
 * contract : (int widgetId, unsigned char mask, int enabled) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT RETURNS "FOUND", NOT "APPLIED"
 *
 * No property table and no handler -- a direct call, and the return is `widget != 0`. The
 * table-dispatched setters return whatever their handler returned, so this one's success
 * value means something different. It also checks a different type tag (`0x245e20`).
 */
int vaFrameContainerSetLocalFlag_Metropolis(int widgetId, unsigned char mask, int enabled)
{
    void *widget = findTypedWidget(widgetId, g_containerTypeTag);

    if (widget != 0) {
        uiFrameContainerSetLocalFlag_Metropolis(widget, mask, enabled);
    }
    return widget != 0;
}

/* vaTextAreaWidgetSetJustifyFlags  46 instructions
 * contract : (int widgetId, int horizontal, int vertical) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same direct-call shape against the text-area type tag (`0x245ee0`). Three distinct
 * type tags appear across the family -- frame `0x245d88`, container `0x245e20`, text area
 * `0x245ee0` -- all checked through the same vtable slot `0x10`.
 */
int vaTextAreaWidgetSetJustifyFlags_Metropolis(int widgetId, int horizontal, int vertical)
{
    void *widget = findTypedWidget(widgetId, g_textAreaTypeTag);

    if (widget != 0) {
        uiTextAreaWidgetSetJustifyFlags_Metropolis(widget, horizontal, vertical);
    }
    return widget != 0;
}
