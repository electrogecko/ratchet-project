/* UI reference-count and widget destruction lifecycle (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char vaEngine_Metropolis[]; /* 0x2493d0; state pointer at +4 */
extern unsigned char uiRefCountedVtable_Metropolis[];       /* 0x245d90 */
extern unsigned char uiFrameContainerVtable_Metropolis[];   /* 0x245e28 */
extern unsigned char uiTextAreaVtable_Metropolis[];         /* 0x245ee8 */

extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineGroupHandle_Metropolis(void *engine, int groupIndex);
extern void uiFrameContainerReleaseChildren_Metropolis(void *widget);
extern void cppOperatorDeleteNoop_Metropolis(void *object);

#define OBJECT_REFCOUNT(object) (*(int *)((unsigned char *)(object) + 0x00))
#define OBJECT_VTABLE(object) (*(void **)((unsigned char *)(object) + 0x08))
#define WIDGET_PRIVATE(widget) (*(unsigned char **)((unsigned char *)(widget) + 0x2c))
#define ENGINE_STATE(engine) (*(void **)((unsigned char *)(engine) + 0x04))

typedef void (*UiGroupFreeFn)(void *group, void *allocation);

static void uiFreeWidgetPrivateAllocation(void *widget)
{
    void *engine = vaEngine_Metropolis;
    void *allocatorGroup;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    allocatorGroup = uiGetEngineGroupHandle_Metropolis(engine, 1);
    if (allocatorGroup != 0) {
        UiGroupFreeFn freeAllocation =
            *(UiGroupFreeFn *)((unsigned char *)*(void **)allocatorGroup + 0x0c);
        freeAllocation(allocatorGroup, WIDGET_PRIVATE(widget));
        WIDGET_PRIVATE(widget) = 0;
    }
}

/* uiRefCountedConstruct_Metropolis  6 instructions
 * proposed : uiRefCountedConstruct  == uiRefCountedConstruct_Metropolis 0x4d4ba0
 * contract : (void *object) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : only the refcount and vtable fields are initialized
 * evidence : stores zero at +0, the base vtable at +8, and returns the input object
 */
void *uiRefCountedConstruct_Metropolis(void *object)
{
    OBJECT_REFCOUNT(object) = 0;
    OBJECT_VTABLE(object) = uiRefCountedVtable_Metropolis;
    return object;
}

/* uiReleaseRefCountedObject_Metropolis  6 instructions
 * proposed : uiReleaseRefCountedObject  == uiReleaseRefCountedObject_Metropolis 0x4d4bd0
 * contract : (void *object) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a zero count saturates instead of underflowing; the object is never freed
 * evidence : decrements +0 only when nonzero, then reloads and returns the stored count
 */
int uiReleaseRefCountedObject_Metropolis(void *object)
{
    if (OBJECT_REFCOUNT(object) != 0) {
        OBJECT_REFCOUNT(object)--;
    }
    return OBJECT_REFCOUNT(object);
}

/* uiRefCountedDestroyBaseOrFree_Metropolis  11 instructions
 * proposed : uiRefCountedDestroyBaseOrFree  == uiRefCountedDestroyBaseOrFree_Metropolis 0x4d4be8
 * contract : (void *object, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : restores the base vtable and invokes the delete shim only for flag bit zero
 */
void uiRefCountedDestroyBaseOrFree_Metropolis(void *object, int destroyFlags)
{
    OBJECT_VTABLE(object) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(object);
    }
}

/* uiWidgetDestroyBaseOrFree_Metropolis  12 instructions
 * proposed : uiWidgetDestroyBaseOrFree  == uiWidgetDestroyBaseOrFree_Metropolis 0x4db548
 * contract : (void *widget, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : the generic widget destructor has the same base-vtable restore and conditional
 *            delete sequence as the reference-count base destructor
 */
void uiWidgetDestroyBaseOrFree_Metropolis(void *widget, int destroyFlags)
{
    OBJECT_VTABLE(widget) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(widget);
    }
}

/* uiDestroyFrameContainerWidget_Metropolis  73 instructions
 * proposed : uiDestroyFrameContainerWidget  == uiDestroyFrameContainerWidget_Metropolis 0x4db888
 * contract : (void *widget, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget+0x2c is dereferenced once before any null check; allocator absence leaves
 *            the private pointer installed even though all owned references were cleared
 * evidence : the derived vtable is installed, children are released, private references are
 *            cleared in retail order, group 1 frees the block, then the base vtable is restored
 *
 * ## THE +0x44 REFERENCE IS CHECKED TWICE
 *
 * Retail releases private+0x44 and clears it, reloads the same private-block pointer from the
 * widget, and checks/clears +0x44 again. In ordinary execution the second check sees null. The
 * following reverse loop owns only the sixteen pointer slots at +0x00..+0x3c.
 */
void uiDestroyFrameContainerWidget_Metropolis(void *widget, int destroyFlags)
{
    unsigned char *privateData;
    int slot;

    OBJECT_VTABLE(widget) = uiFrameContainerVtable_Metropolis;
    uiFrameContainerReleaseChildren_Metropolis(widget);

    privateData = WIDGET_PRIVATE(widget);
    if (*(void **)(privateData + 0x44) != 0) {
        (void)uiReleaseRefCountedObject_Metropolis(*(void **)(privateData + 0x44));
    }
    *(void **)(privateData + 0x44) = 0;

    privateData = WIDGET_PRIVATE(widget);
    if (*(void **)(privateData + 0x44) != 0) {
        (void)uiReleaseRefCountedObject_Metropolis(*(void **)(privateData + 0x44));
    }
    *(void **)(privateData + 0x44) = 0;

    if (privateData != 0) {
        for (slot = 15; slot >= 0; slot--) {
            void **owned = (void **)(privateData + slot * 4);
            if (*owned != 0) {
                (void)uiReleaseRefCountedObject_Metropolis(*owned);
            }
            *owned = 0;
        }
    }

    uiFreeWidgetPrivateAllocation(widget);
    OBJECT_VTABLE(widget) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(widget);
    }
}

/* uiDestroyFrameWidget_Metropolis  12 instructions
 * proposed : uiDestroyFrameWidget  == uiDestroyFrameWidget_Metropolis 0x4dd708
 * contract : (void *widget, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : restores the base vtable and conditionally invokes the delete shim
 */
void uiDestroyFrameWidget_Metropolis(void *widget, int destroyFlags)
{
    OBJECT_VTABLE(widget) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(widget);
    }
}

/* uiDestroyTextWidget_Metropolis  12 instructions
 * proposed : uiDestroyTextWidget  == uiDestroyTextWidget_Metropolis 0x4ddeb8
 * contract : (void *widget, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : restores the base vtable and conditionally invokes the delete shim
 */
void uiDestroyTextWidget_Metropolis(void *widget, int destroyFlags)
{
    OBJECT_VTABLE(widget) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(widget);
    }
}

/* uiDestroyTextAreaWidget_Metropolis  39 instructions
 * proposed : uiDestroyTextAreaWidget  == uiDestroyTextAreaWidget_Metropolis 0x4de0e0
 * contract : (void *widget, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocator-group absence leaves widget+0x2c unchanged
 * evidence : installs the text-area vtable, lazily resolves engine group 1, calls its +0x0c
 *            free method, restores the base vtable, and conditionally invokes the delete shim
 */
void uiDestroyTextAreaWidget_Metropolis(void *widget, int destroyFlags)
{
    OBJECT_VTABLE(widget) = uiTextAreaVtable_Metropolis;
    uiFreeWidgetPrivateAllocation(widget);
    OBJECT_VTABLE(widget) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(widget);
    }
}

/* uiDestroyAnimWidget_Metropolis  12 instructions
 * proposed : uiDestroyAnimWidget  == uiDestroyAnimWidget_Metropolis 0x4df938
 * contract : (void *widget, int destroyFlags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : restores the base vtable and conditionally invokes the delete shim
 */
void uiDestroyAnimWidget_Metropolis(void *widget, int destroyFlags)
{
    OBJECT_VTABLE(widget) = uiRefCountedVtable_Metropolis;
    if ((destroyFlags & 1) != 0) {
        cppOperatorDeleteNoop_Metropolis(widget);
    }
}
