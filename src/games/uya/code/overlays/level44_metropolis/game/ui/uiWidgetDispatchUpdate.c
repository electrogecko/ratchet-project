/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiWidgetDispatchUpdate */

#include "uya_overlay_types.h"
extern int uiWidgetHasPackedFlag_Metropolis(void *widget, int mask);
extern int uiRefCountedIsBaseType_Metropolis(void *object, int typeTag);
extern void uiFlushGifPaging_Metropolis(void);
extern void uiBeginGifPaging_Metropolis(void);
extern void uiRefCountedConstruct_Metropolis(void *);
extern unsigned char g_uiBaseWidgetVtable_Metropolis[]; /* 0x245df8 */
#define WIDGET_FLAGS(widget) (*(unsigned int *)((unsigned char *)(widget) + 0x0c))
#define WIDGET_VTABLE(widget) (*(unsigned char **)((unsigned char *)(widget) + 0x08))
typedef int (*UiWidgetMeasureFn)(void *widget, void *rect);
typedef void (*UiWidgetUpdateFn)(void *widget, void *context);
typedef void (*UiWidgetDrawFn)(void *widget, void *drawContext);

/* uiWidgetDispatchUpdate_Metropolis  19 instructions
 * proposed : uiWidgetDispatchUpdate  == uiWidgetDispatchUpdate_Metropolis 0x4db480
 * contract : (void *widget, void *context) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : packed flag 1 gates vtable method +0x18
 */
void uiWidgetDispatchUpdate_Metropolis(void *widget, void *context)
{
    UiWidgetUpdateFn update;

    if (!uiWidgetHasPackedFlag_Metropolis(widget, 1)) {
        return;
    }
    update = *(UiWidgetUpdateFn *)(WIDGET_VTABLE(widget) + 0x18);
    update(widget, context);
}

/* uiWidgetDispatchDraw_Metropolis  28 instructions
 * proposed : uiWidgetDispatchDraw  == uiWidgetDispatchDraw_Metropolis 0x4db4d0
 * contract : (void *widget, void *drawContext) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : packed flag 1 gates vtable method +0x1c; independently, flag 0x4000 flushes
 *            and then restarts GIF paging even when draw itself was disabled
 */
void uiWidgetDispatchDraw_Metropolis(void *widget, void *drawContext)
{
    UiWidgetDrawFn draw;

    if (uiWidgetHasPackedFlag_Metropolis(widget, 1)) {
        draw = *(UiWidgetDrawFn *)(WIDGET_VTABLE(widget) + 0x1c);
        draw(widget, drawContext);
    }
    if (uiWidgetHasPackedFlag_Metropolis(widget, 0x4000)) {
        uiFlushGifPaging_Metropolis();
        uiBeginGifPaging_Metropolis();
    }
}

