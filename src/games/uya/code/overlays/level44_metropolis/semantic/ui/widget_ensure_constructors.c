/* Widget ensure/create allocation pattern (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void *(*UiWidgetInitFn)(void *widget);
typedef void *(*UiAllocatorAllocFn)(void *allocator, int byteSize);
typedef void (*UiAllocatorFreeFn)(void *allocator, void *block);
typedef void (*UiWidgetDestroyFn)(void *widget, int flags);

extern unsigned char vaEngine_Metropolis[];
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void *uiGetEngineGroupHandle_Metropolis(void *engine, int allocatorIndex);
extern void uiSetCurrentFontLineHeight_Metropolis(int byteSize);
extern int uiGetCurrentFontLineHeight_Metropolis(void);
extern int uiGroupHasWidgetId_Metropolis(void *group, int widgetId);
extern int uiBindWidgetIdInGroup_Metropolis(void *group, void *widget, int widgetId);
extern void *cppPlacementNewReturnBlock_Metropolis(int byteSize, void *block);
extern void *uiInitFrameContainerWidget_Metropolis(void *widget);
extern void *uiInitAnimWidget_Metropolis(void *widget);
extern void *uiInitFrameWidget_Metropolis(void *widget);
extern void *uiInitTextWidget_Metropolis(void *widget);
extern void *uiInitRectangleWidget_Metropolis(void *widget);
extern void *uiInitTextAreaWidget_Metropolis(void *widget);

static void *uiEnsureEngineReady_Metropolis(void)
{
    void *engine = vaEngine_Metropolis;
    if (*(void **)(vaEngine_Metropolis + 4) == 0)
        engine = uiInitEngineState_Metropolis();
    return engine;
}

static int uiEnsureWidgetWithInitializer_Metropolis(
    int widgetId, int byteSize, UiWidgetInitFn initialize)
{
    void *engine = uiEnsureEngineReady_Metropolis();
    void *group = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    void *allocator;
    void *block;
    void *widget;
    void **vtable;
    int allocationSize;
    int bound = 0;

    uiSetCurrentFontLineHeight_Metropolis(byteSize);
    allocationSize = uiGetCurrentFontLineHeight_Metropolis();
    if (group == 0 || uiGroupHasWidgetId_Metropolis(group, widgetId) != 0)
        return 0;

    allocator = uiGetEngineGroupHandle_Metropolis(uiEnsureEngineReady_Metropolis(), 1);
    vtable = *(void ***)allocator;
    block = ((UiAllocatorAllocFn)vtable[2])(allocator, allocationSize);
    if (block == 0)
        return 0;

    widget = cppPlacementNewReturnBlock_Metropolis(byteSize, block);
    widget = initialize(widget);
    bound = uiBindWidgetIdInGroup_Metropolis(group, widget, widgetId) != 0;
    if (!bound) {
        vtable = *(void ***)((unsigned char *)widget + 8);
        ((UiWidgetDestroyFn)vtable[2])(widget, 2);
        allocator = uiGetEngineGroupHandle_Metropolis(uiEnsureEngineReady_Metropolis(), 1);
        vtable = *(void ***)allocator;
        ((UiAllocatorFreeFn)vtable[3])(allocator, block);
    }
    return bound;
}

/* uiEnsureFrameWidget30_Metropolis  90 instructions
 * proposed : uiEnsureFrameContainerWidget  == uiEnsureFrameWidget30_Metropolis 0x49bf58
 * contract : (int widgetId) -> int created-and-bound boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : existing IDs return false; allocator/group/vtables are assumed valid after lookup
 * evidence : size 0x30, allocator slot 1, placement new, frame-container init 0x4db7a8;
 *            bind failure destroys with flags 2 then frees the original block
 */
int uiEnsureFrameWidget30_Metropolis(int widgetId)
{
    return uiEnsureWidgetWithInitializer_Metropolis(
        widgetId, 0x30, uiInitFrameContainerWidget_Metropolis);
}

/* uiEnsureFrameWidget48_Metropolis  90 instructions
 * proposed : uiEnsureAnimWidget  == uiEnsureFrameWidget48_Metropolis 0x49c0c0
 * contract : (int widgetId) -> int created-and-bound boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : existing IDs return false; initialization/bind failure path is unchecked internally
 * evidence : exact shared ensure topology with size 0x48 and animation init 0x4df468
 */
int uiEnsureFrameWidget48_Metropolis(int widgetId)
{
    return uiEnsureWidgetWithInitializer_Metropolis(widgetId, 0x48, uiInitAnimWidget_Metropolis);
}

/* uiEnsureFrameWidget54_Metropolis  90 instructions
 * proposed : uiEnsureFrameWidget  == uiEnsureFrameWidget54_Metropolis 0x49c228
 * contract : (int widgetId) -> int created-and-bound boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : existing IDs return false; initialization/bind failure path is unchecked internally
 * evidence : exact shared ensure topology with size 0x54 and frame-widget init 0x4dc960
 */
int uiEnsureFrameWidget54_Metropolis(int widgetId)
{
    return uiEnsureWidgetWithInitializer_Metropolis(widgetId, 0x54, uiInitFrameWidget_Metropolis);
}

/* uiEnsureTextWidget64_Metropolis  90 instructions
 * proposed : uiEnsureTextWidget  == uiEnsureTextWidget64_Metropolis 0x49dec8
 * contract : (int widgetId) -> int created-and-bound boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : existing IDs return false; initialization/bind failure path is unchecked internally
 * evidence : exact shared ensure topology with size 0x64 and text-widget init 0x4dd768
 */
int uiEnsureTextWidget64_Metropolis(int widgetId)
{
    return uiEnsureWidgetWithInitializer_Metropolis(widgetId, 0x64, uiInitTextWidget_Metropolis);
}

/* uiEnsureWidget3c_Metropolis  90 instructions
 * proposed : uiEnsureRectangleWidget  == uiEnsureWidget3c_Metropolis 0x4d7e60
 * contract : (int widgetId) -> int created-and-bound boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : existing IDs return false; initialization/bind failure path is unchecked internally
 * evidence : exact shared ensure topology with size 0x3c and rectangle init 0x4dbfb0
 */
int uiEnsureWidget3c_Metropolis(int widgetId)
{
    return uiEnsureWidgetWithInitializer_Metropolis(widgetId, 0x3c, uiInitRectangleWidget_Metropolis);
}

/* uiEnsureWidget38_Metropolis  90 instructions
 * proposed : uiEnsureTextAreaWidget  == uiEnsureWidget38_Metropolis 0x4d7fc8
 * contract : (int widgetId) -> int created-and-bound boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : existing IDs return false; initialization/bind failure path is unchecked internally
 * evidence : exact shared ensure topology with size 0x38 and text-area init 0x4ddf08
 */
int uiEnsureWidget38_Metropolis(int widgetId)
{
    return uiEnsureWidgetWithInitializer_Metropolis(widgetId, 0x38, uiInitTextAreaWidget_Metropolis);
}
