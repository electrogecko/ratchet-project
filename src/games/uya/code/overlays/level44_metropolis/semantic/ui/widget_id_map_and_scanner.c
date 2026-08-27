/* Widget-id hash map and incremental dead-widget collector (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char vaEngine_Metropolis[]; /* 0x2493d0; state pointer at +4 */
extern unsigned char g_uiWidgetIdScanIterator0_Metropolis[]; /* 0x249318 */
extern unsigned char g_uiWidgetIdScanIterator1_Metropolis[]; /* 0x249330 */
extern unsigned char g_uiWidgetIdScanIterator2_Metropolis[]; /* 0x249348 */
extern unsigned char g_uiWidgetIdScanIterator3_Metropolis[]; /* 0x249360 */
extern unsigned char g_uiWidgetIdScanIterator4_Metropolis[]; /* 0x249378 */
extern int g_uiWidgetIdScanIterator0Initialized_Metropolis;  /* 0x24932c */
extern int g_uiWidgetIdScanIterator1Initialized_Metropolis;  /* 0x249344 */
extern int g_uiWidgetIdScanIterator2Initialized_Metropolis;  /* 0x24935c */
extern int g_uiWidgetIdScanIterator3Initialized_Metropolis;  /* 0x249374 */
extern int g_uiWidgetIdScanIterator4Initialized_Metropolis;  /* 0x24938c */
extern void *g_uiWidgetIdScanIteratorTable_Metropolis[];     /* 0x245d70 */

extern void *uiEnsureGroupPoolInitialized_Metropolis(int groupIndex);
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineGroupHandle_Metropolis(void *engine, int groupIndex);
extern void *uiInitWidgetIdScanIterator_Metropolis(
    void *iterator, int startId, int endId, int callbackArg, void *callback);

#define ENGINE_STATE(engine) (*(void **)((unsigned char *)(engine) + 0x04))
#define MAP_COUNT(map) (*(int *)((unsigned char *)(map) + 0x04))
#define MAP_KEY(map, index) (*(unsigned int *)((unsigned char *)(map) + 0x08 + (index) * 8))
#define MAP_VALUE(map, index) (*(void **)((unsigned char *)(map) + 0x0c + (index) * 8))
#define MAP_TOMBSTONE ((void *)0x00249a5a)

typedef int (*UiWidgetScanCallback)(int callbackArg, unsigned int widgetId);
typedef void (*UiWidgetDestroyFn)(void *widget, int destroyFlags);
typedef void (*UiAllocatorFreeFn)(void *allocator, void *allocation);

static unsigned int uiWidgetMapProbeIndex(unsigned int key, unsigned int probe)
{
    return ((key & 0x3ff) + (key % 0x3ff) * probe + probe) & 0x3ff;
}

/* uiFindWidgetIdMapEntry_Metropolis  32 instructions
 * proposed : uiFindWidgetIdMapEntry  == uiFindWidgetIdMapEntry_Metropolis 0x4d40c0
 * contract : (void *map, unsigned int widgetId) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : probes up to 1024 entries with `(low10 + (id%1023)*probe + probe)&1023`,
 *            stops at the first null value, and ignores tombstone 0x249a5a
 */
void *uiFindWidgetIdMapEntry_Metropolis(void *map, unsigned int widgetId)
{
    unsigned int probe;

    for (probe = 0; probe < 1024; probe++) {
        unsigned int index = uiWidgetMapProbeIndex(widgetId, probe);
        void *value = MAP_VALUE(map, index);
        if (value == 0) {
            return 0;
        }
        if (MAP_KEY(map, index) == widgetId && value != MAP_TOMBSTONE) {
            return value;
        }
    }
    return 0;
}

/* uiInsertWidgetIdMapEntry_Metropolis  54 instructions
 * proposed : uiInsertWidgetIdMapEntry  == uiInsertWidgetIdMapEntry_Metropolis 0x4d4140
 * contract : (void *map, unsigned int widgetId, void *widget) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : null and tombstone-valued widgets are accepted and still increment the signed
 *            count; a negative corrupted count passes the `<1024` capacity check
 * evidence : rejects an existing live key, reuses the first null/tombstone probe slot, writes
 *            value then key, increments +4, and returns normalized success
 */
int uiInsertWidgetIdMapEntry_Metropolis(void *map, unsigned int widgetId, void *widget)
{
    unsigned int probe;

    if (MAP_COUNT(map) >= 1024 || uiFindWidgetIdMapEntry_Metropolis(map, widgetId) != 0) {
        return 0;
    }
    for (probe = 0; probe < 1024; probe++) {
        unsigned int index = uiWidgetMapProbeIndex(widgetId, probe);
        void *value = MAP_VALUE(map, index);
        if (value == 0 || value == MAP_TOMBSTONE) {
            MAP_VALUE(map, index) = widget;
            MAP_KEY(map, index) = widgetId;
            MAP_COUNT(map)++;
            return 1;
        }
    }
    return 0;
}

/* uiRemoveWidgetIdMapEntry_Metropolis  36 instructions
 * proposed : uiRemoveWidgetIdMapEntry  == uiRemoveWidgetIdMapEntry_Metropolis 0x4d4218
 * contract : (void *map, unsigned int widgetId) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : follows the same probe sequence, stops at null, replaces a matching live value
 *            with tombstone 0x249a5a, decrements the signed count, and returns the old value
 */
void *uiRemoveWidgetIdMapEntry_Metropolis(void *map, unsigned int widgetId)
{
    unsigned int probe;

    for (probe = 0; probe < 1024; probe++) {
        unsigned int index = uiWidgetMapProbeIndex(widgetId, probe);
        void *value = MAP_VALUE(map, index);
        if (value == 0) {
            return 0;
        }
        if (value != MAP_TOMBSTONE && MAP_KEY(map, index) == widgetId) {
            MAP_VALUE(map, index) = MAP_TOMBSTONE;
            MAP_COUNT(map)--;
            return value;
        }
    }
    return 0;
}

/* uiActivateDeferredWidgetById_Metropolis  78 instructions
 * proposed : uiCollectUnreferencedWidgetMapSlot  == uiActivateDeferredWidgetById_Metropolis 0x4d3e00
 * contract : (int groupIndex, int mapSlotIndex) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first direct slot read is completely unchecked; the later signed `<1024`
 *            check still accepts negative indices; allocator group 1 is dereferenced without
 *            a null check
 * evidence : reads the primary map by physical slot, requires a live widget with refcount zero,
 *            removes its key, invokes vtable +8 with flags 2, and frees it through allocator 1
 */
int uiCollectUnreferencedWidgetMapSlot_Metropolis(int groupIndex, int mapSlotIndex)
{
    unsigned char *groupData = uiEnsureGroupPoolInitialized_Metropolis(groupIndex);
    unsigned char *map = groupData + 0x1c4;
    void *widget = MAP_VALUE(map, mapSlotIndex);
    unsigned int widgetId = 0;
    void *engine;
    void *allocator;
    UiWidgetDestroyFn destroy;
    UiAllocatorFreeFn freeAllocation;

    if (widget == 0 || widget == MAP_TOMBSTONE || mapSlotIndex >= 1024) {
        widget = 0;
    }
    if (widget == 0 || *(int *)widget != 0) {
        return 0;
    }

    if (MAP_VALUE(map, mapSlotIndex) != 0 &&
        MAP_VALUE(map, mapSlotIndex) != MAP_TOMBSTONE && mapSlotIndex < 1024) {
        widgetId = MAP_KEY(map, mapSlotIndex);
    }
    (void)uiRemoveWidgetIdMapEntry_Metropolis(map, widgetId);

    destroy = *(UiWidgetDestroyFn *)(*(unsigned char **)((unsigned char *)widget + 0x08) + 0x08);
    destroy(widget, 2);

    engine = vaEngine_Metropolis;
    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    allocator = uiGetEngineGroupHandle_Metropolis(engine, 1);
    freeAllocation = *(UiAllocatorFreeFn *)((unsigned char *)*(void **)allocator + 0x0c);
    freeAllocation(allocator, widget);
    return 1;
}

/* uiGetWidgetIdScanIterator_Metropolis  71 instructions
 * proposed : uiGetWidgetIdScanIterator  == uiGetWidgetIdScanIterator_Metropolis 0x4d3f38
 * contract : (int iteratorIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the final five-entry pointer-table lookup is unchecked
 * evidence : lazily constructs five 0..1023 iterators using collector callback 0x4d3e00 and
 *            callback arguments 0,1,2,3,3, then indexes the table at 0x245d70
 */
void *uiGetWidgetIdScanIterator_Metropolis(int iteratorIndex)
{
    void *callback = (void *)uiCollectUnreferencedWidgetMapSlot_Metropolis;

    if (g_uiWidgetIdScanIterator0Initialized_Metropolis == 0) {
        uiInitWidgetIdScanIterator_Metropolis(
            g_uiWidgetIdScanIterator0_Metropolis, 0, 0x3ff, 0, callback);
        g_uiWidgetIdScanIterator0Initialized_Metropolis = 1;
    }
    if (g_uiWidgetIdScanIterator1Initialized_Metropolis == 0) {
        uiInitWidgetIdScanIterator_Metropolis(
            g_uiWidgetIdScanIterator1_Metropolis, 0, 0x3ff, 1, callback);
        g_uiWidgetIdScanIterator1Initialized_Metropolis = 1;
    }
    if (g_uiWidgetIdScanIterator2Initialized_Metropolis == 0) {
        uiInitWidgetIdScanIterator_Metropolis(
            g_uiWidgetIdScanIterator2_Metropolis, 0, 0x3ff, 2, callback);
        g_uiWidgetIdScanIterator2Initialized_Metropolis = 1;
    }
    if (g_uiWidgetIdScanIterator3Initialized_Metropolis == 0) {
        uiInitWidgetIdScanIterator_Metropolis(
            g_uiWidgetIdScanIterator3_Metropolis, 0, 0x3ff, 3, callback);
        g_uiWidgetIdScanIterator3Initialized_Metropolis = 1;
    }
    if (g_uiWidgetIdScanIterator4Initialized_Metropolis == 0) {
        uiInitWidgetIdScanIterator_Metropolis(
            g_uiWidgetIdScanIterator4_Metropolis, 0, 0x3ff, 3, callback);
        g_uiWidgetIdScanIterator4Initialized_Metropolis = 1;
    }
    return g_uiWidgetIdScanIteratorTable_Metropolis[iteratorIndex];
}

/* uiWidgetIdScanAdvanceRange_Metropolis  29 instructions
 * proposed : uiWidgetIdScanAdvanceRange  == uiWidgetIdScanAdvanceRange_Metropolis 0x4d48d8
 * contract : (void *iterator) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : invokes callback(+0x10) for every unsigned id from start +8 through the dynamically
 *            re-read inclusive end +4 and ORs normalized callback results without changing +0
 */
int uiWidgetIdScanAdvanceRange_Metropolis(void *iterator)
{
    unsigned char *it = iterator;
    unsigned int widgetId = *(unsigned int *)(it + 0x08);
    int any = 0;

    while (widgetId <= *(unsigned int *)(it + 0x04)) {
        UiWidgetScanCallback callback = *(UiWidgetScanCallback *)(it + 0x10);
        any |= callback(*(int *)(it + 0x0c), widgetId) != 0;
        widgetId++;
    }
    return any;
}

/* uiWidgetIdScanAdvance_Metropolis  34 instructions
 * proposed : uiWidgetIdScanAdvance  == uiWidgetIdScanAdvance_Metropolis 0x4d4950
 * contract : (void *iterator, int stepCount) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : range endpoints and current id are trusted; unsigned increment can wrap
 * evidence : for each positive step, invokes the callback at current +0, increments it, wraps
 *            to start +8 when the new value exceeds end +4, and ORs normalized results
 */
int uiWidgetIdScanAdvance_Metropolis(void *iterator, int stepCount)
{
    unsigned char *it = iterator;
    int any = 0;

    while (stepCount > 0) {
        UiWidgetScanCallback callback = *(UiWidgetScanCallback *)(it + 0x10);
        unsigned int current = *(unsigned int *)(it + 0x00);
        unsigned int next;
        stepCount--;
        any |= callback(*(int *)(it + 0x0c), current) != 0;
        next = current + 1;
        *(unsigned int *)(it + 0x00) = next;
        if (*(unsigned int *)(it + 0x04) < next) {
            next = *(unsigned int *)(it + 0x08);
        }
        *(unsigned int *)(it + 0x00) = next;
    }
    return any;
}
