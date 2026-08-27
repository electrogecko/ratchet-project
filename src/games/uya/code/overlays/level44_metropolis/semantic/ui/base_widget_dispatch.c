/* Generic widget flags, geometry access, type tests, and vtable dispatch (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int uiWidgetHasPackedFlag_Metropolis(void *widget, int mask);
extern int uiRefCountedIsBaseType_Metropolis(void *object, int typeTag);
extern void uiFlushGifPaging_Metropolis(void);
extern void uiBeginGifPaging_Metropolis(void);
extern void uiRefCountedConstruct_Metropolis(void *);
extern unsigned char g_uiBaseWidgetVtable_Metropolis[]; /* 0x245df8 */
void uiWidgetSetPackedFlag_Metropolis(void *,unsigned int,int);
void uiWidgetSetAlignmentBits_Metropolis(void *,unsigned int,unsigned int);

#define WIDGET_FLAGS(widget) (*(unsigned int *)((unsigned char *)(widget) + 0x0c))
#define WIDGET_VTABLE(widget) (*(unsigned char **)((unsigned char *)(widget) + 0x08))

typedef int (*UiWidgetMeasureFn)(void *widget, void *rect);
typedef void (*UiWidgetUpdateFn)(void *widget, void *context);
typedef void (*UiWidgetDrawFn)(void *widget, void *drawContext);

/* uiInitBaseWidget_Metropolis 79 instructions
 * proposed : uiInitBaseWidget == TSV_symbol 0x4db1d8
 * contract : construct reference base, install base-widget vtable/default flags and normalized geometry
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget is unchecked; the color word is intentionally written twice (0x80808080 then 0x40000000)
 * evidence : objdump stores six zero floats, applies nine independent flag operations, alignment 3/3,
 *            position .5/.5, size 1/1, padding .005/.005, and final word +0x28 = 0x40000000
 */
void *uiInitBaseWidget_Metropolis(void *widget)
{
    unsigned char *w=(unsigned char *)widget;
    uiRefCountedConstruct_Metropolis(widget);
    *(float *)(w+0x10)=0.0f; *(float *)(w+0x14)=0.0f;
    *(float *)(w+0x18)=0.0f; *(float *)(w+0x1c)=0.0f;
    *(float *)(w+0x20)=0.0f; *(float *)(w+0x24)=0.0f;
    *(void **)(w+8)=g_uiBaseWidgetVtable_Metropolis;
    *(unsigned int *)(w+0x28)=0x80808080;
    uiWidgetSetPackedFlag_Metropolis(widget,1,1); uiWidgetSetPackedFlag_Metropolis(widget,2,0);
    uiWidgetSetPackedFlag_Metropolis(widget,4,1); uiWidgetSetPackedFlag_Metropolis(widget,8,1);
    uiWidgetSetPackedFlag_Metropolis(widget,0x20,0); uiWidgetSetPackedFlag_Metropolis(widget,0x10,0);
    uiWidgetSetPackedFlag_Metropolis(widget,0x40,0); uiWidgetSetPackedFlag_Metropolis(widget,0x80,0);
    uiWidgetSetPackedFlag_Metropolis(widget,0x100,0);
    uiWidgetSetAlignmentBits_Metropolis(widget,3,3);
    *(float *)(w+0x10)=0.5f; *(float *)(w+0x14)=0.5f;
    *(float *)(w+0x18)=1.0f; *(float *)(w+0x1c)=1.0f;
    *(unsigned int *)(w+0x28)=0x40000000;
    *(unsigned int *)(w+0x20)=0x3ba3d70a; *(unsigned int *)(w+0x24)=0x3ba3d70a;
    return widget;
}

/* uiWidgetSetPackedFlag_Metropolis  9 instructions
 * proposed : uiWidgetSetPackedFlag  == uiWidgetSetPackedFlag_Metropolis 0x4db320
 * contract : (void *widget, unsigned int mask, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : nonzero enabled ORs the mask into +0x0c; zero ANDs its complement
 */
void uiWidgetSetPackedFlag_Metropolis(void *widget, unsigned int mask, int enabled)
{
    if (enabled != 0) {
        WIDGET_FLAGS(widget) |= mask;
    } else {
        WIDGET_FLAGS(widget) &= ~mask;
    }
}

/* uiWidgetSetAlignmentBits_Metropolis  13 instructions
 * proposed : uiWidgetSetAlignmentBits  == uiWidgetSetAlignmentBits_Metropolis 0x4db358
 * contract : (void *widget, unsigned int horizontal, unsigned int vertical) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : inputs are shifted without a 2-bit mask, so values above three spill into
 *            neighboring flags; the second field clear may erase part of horizontal's spill
 * evidence : retail clears 0x600, ORs horizontal<<9, clears 0x1800, then ORs vertical<<11
 */
void uiWidgetSetAlignmentBits_Metropolis(
    void *widget,
    unsigned int horizontal,
    unsigned int vertical)
{
    unsigned int flags = WIDGET_FLAGS(widget);

    flags &= ~0x600u;
    flags |= horizontal << 9;
    flags &= ~0x1800u;
    flags |= vertical << 11;
    WIDGET_FLAGS(widget) = flags;
}

/* uiWidgetGetAlignmentBits_Metropolis  9 instructions
 * proposed : uiWidgetGetAlignmentBits  == uiWidgetGetAlignmentBits_Metropolis 0x4db390
 * contract : (void *widget, int *outHorizontal, int *outVertical) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : extracts two bits at shifts 9 and 11 from packed flags +0x0c
 */
void uiWidgetGetAlignmentBits_Metropolis(
    void *widget,
    int *outHorizontal,
    int *outVertical)
{
    *outHorizontal = (int)((WIDGET_FLAGS(widget) >> 9) & 3);
    *outVertical = (int)((WIDGET_FLAGS(widget) >> 11) & 3);
}

/* uiWidgetGetBasePosition_Metropolis  5 instructions
 * proposed : uiWidgetGetBasePosition  == uiWidgetGetBasePosition_Metropolis 0x4db3c8
 * contract : (void *widget, float *outX, float *outY) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : copies the float words at widget +0x10 and +0x14 to the two outputs
 */
void uiWidgetGetBasePosition_Metropolis(void *widget, float *outX, float *outY)
{
    *outX = *(float *)((unsigned char *)widget + 0x10);
    *outY = *(float *)((unsigned char *)widget + 0x14);
}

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

/* uiWidgetDispatchMeasure_Metropolis  21 instructions
 * proposed : uiWidgetDispatchMeasure  == uiWidgetDispatchMeasure_Metropolis 0x4db428
 * contract : (void *widget, void *rect) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : packed flag 1 gates vtable method +0x14; disabled widgets return zero
 */
int uiWidgetDispatchMeasure_Metropolis(void *widget, void *rect)
{
    UiWidgetMeasureFn measure;

    if (!uiWidgetHasPackedFlag_Metropolis(widget, 1)) {
        return 0;
    }
    measure = *(UiWidgetMeasureFn *)(WIDGET_VTABLE(widget) + 0x14);
    return measure(widget, rect);
}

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
