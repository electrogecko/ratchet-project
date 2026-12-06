/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiWidgetIsBaseTypeOrDefault */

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

/* uiWidgetIsBaseTypeOrDefault_Metropolis  11 instructions
 * proposed : uiWidgetIsBaseTypeOrDefault  == uiWidgetIsBaseTypeOrDefault_Metropolis 0x4db3f8
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : type 1 returns true directly; every other tag delegates to the reference-count
 *            base predicate, which recognizes type zero
 */
int uiWidgetIsBaseTypeOrDefault_Metropolis(void *widget, int typeTag)
{
    if (typeTag == 1) {
        return 1;
    }
    return uiRefCountedIsBaseType_Metropolis(widget, typeTag);
}

