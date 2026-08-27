/* Moby deletion, guber master/event creation, sound by oclass, UI layer slots, track control
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyFreePVars_Metropolis(void *pvars);
extern void mobyDetachManipulator_Metropolis(void *moby, void *manip);
extern void mobySetGridBounds_Metropolis(void *moby, int bounds);
extern void *guberEventAlloc_Metropolis(void);
extern void guberEventSetTiming_Metropolis(void *event, int delay, int duration);
extern void *vaSoundPlayFunc_Metropolis(int def, unsigned int flags, void *owner, int a);
extern void uiReleaseRefCountedObject_Metropolis(void *obj);
extern void uiRetainRefCountedObject_Metropolis(void *obj);
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int widgetId);
extern int uiGetGroupIndex_Metropolis(void *group);
extern void *uiGetWidgetIdScanIterator_Metropolis(int groupIndex);
extern void uiWidgetIdScanAdvanceRange_Metropolis(void *iterator);
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void *uiPropertyTableFindOrInsertColorSetHandler_Metropolis(void *table, int key);

extern unsigned char *mobyDynamicStart_Metropolis;
extern int mobyPVarPoolStart_Metropolis;
extern int mobyPVarPoolBlockCount_Metropolis;
extern int g_effectPhaseClock;            /* 0x2412ac */
extern void **guberMasterFreeListByFamily_Metropolis;
extern void **guberMasterActiveListByFamily_Metropolis;
extern unsigned int g_localUidNibble;     /* 0x1a5e58 */
extern unsigned char mobyMClassByOClass_Metropolis[];
extern int mobyClassByMClass_Metropolis[];
extern unsigned char vaEngine_Metropolis[];
extern int g_uiEngineInited;              /* 0x2493d4 */
extern void *g_widgetTypeTag;             /* 0x245df0 */
extern void *g_frameWidgetTypeTag;        /* 0x245d88 */
extern unsigned char g_uiPropertyTable[]; /* 0x2f6938 */

#define MOBY_STATE     0x0020
#define MOBY_COLLCNT   0x0028
#define MOBY_PVAR      0x0068
#define MOBY_MANIPS    0x00C0

#define MASTER_UID      0x00
#define MASTER_NEXT     0x04
#define MASTER_PREV     0x08
#define MASTER_CALLBACK 0x0C

#define EVENT_HEADER    0x00
#define EVENT_TARGET    0x04
#define EVENT_CURSOR    0x08
#define EVENT_ROUTE     0x0C
#define EVENT_QUEUED    0x10

#define LAYER_SLOT_BASE 0x50
#define LAYER_COUNT     0x23

/* vaMobyDeleteFunc  49 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## STATIC MOBYS GET STATE 0xfd, DYNAMIC ONES 0xfe
 *
 * `moby < mobyDynamicStart` selects the static path, which sets `0xfd` and does nothing
 * else -- no pvar free, no manipulator detach. So a static moby is deactivated in place
 * while a dynamic one is torn down. Both then share the trailing two statements.
 *
 * ## THE PVAR FREE ONLY HAPPENS FOR POOL-ALLOCATED BLOCKS
 *
 * A pvar pointer below `mobyPVarPoolStart`, or at or beyond
 * `poolStart + blockCount * 0x40`, is **left alone** -- it belongs to something else. Only a
 * pointer inside the pool is returned to it. So mobys can carry pvars owned by the level
 * data and deleting them must not free those.
 *
 * ## The manipulator loop is entered by a `goto` into its body
 *
 * Both the "no pvar" and "freed pvar" paths jump to the loop's *load*, skipping the initial
 * read the other two paths perform. That is why the emitted control flow cannot be expressed
 * as a plain `while` without duplicating the load -- which is what the reconstruction below
 * does.
 *
 * The loop also re-reads `moby->activeManipulatorList` as the detach argument rather than
 * using the loop variable, so it always detaches the current head.
 *
 * ## The grid-bounds sentinel is `0x80807f7f`
 *
 * Written as `-0x7f7f8081`. Two mirrored halfwords, presumably "outside every cell".
 */
void vaMobyDeleteFunc_Metropolis(unsigned char *moby)
{
    unsigned char *pvars;
    void *manip;

    if (moby < mobyDynamicStart_Metropolis) {
        moby[MOBY_STATE] = 0xFD;
    } else {
        pvars = *(unsigned char **)(moby + MOBY_PVAR);
        moby[MOBY_STATE] = 0xFE;

        if (pvars != 0) {
            if ((int)pvars >= mobyPVarPoolStart_Metropolis
                && (int)pvars < mobyPVarPoolStart_Metropolis
                                    + mobyPVarPoolBlockCount_Metropolis * 0x40) {
                mobyFreePVars_Metropolis(pvars);
                *(void **)(moby + MOBY_PVAR) = 0;
            } else {
                manip = *(void **)(moby + MOBY_MANIPS);
                while (manip != 0) {
                    mobyDetachManipulator_Metropolis(moby,
                                                     *(void **)(moby + MOBY_MANIPS));
                    manip = *(void **)(moby + MOBY_MANIPS);
                }
            }
        }
        manip = *(void **)(moby + MOBY_MANIPS);
        while (manip != 0) {
            mobyDetachManipulator_Metropolis(moby, *(void **)(moby + MOBY_MANIPS));
            manip = *(void **)(moby + MOBY_MANIPS);
        }
    }

    *(int *)(moby + MOBY_COLLCNT) = g_effectPhaseClock + 2;
    mobySetGridBounds_Metropolis(moby, -0x7F7F8081);
}

/* vaCreateMaster  47 instructions
 * contract : (unsigned char *object, int callUpdateNow) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Pops a guber master off its family's free list and links it into the active list.
 *
 * ## IT DEREFERENCES NULL WHEN THE FREE LIST HAS EXACTLY ONE NODE
 *
 *     pGVar1 = master->next;              -- null if this was the last free node
 *     freeList[family] = pGVar1;
 *     pGVar1->prev = 0;                   -- null dereference
 *
 * The successor is stored back as the new head *and* written through, with no check. Every
 * other list operation in this file null-checks before writing `prev`; this one does not. It
 * is a latent crash on pool exhaustion, and it must be reproduced as written.
 *
 * ## The family nibble is read from byte 3 of the object, not by shifting the uid
 *
 * `object[3] & 0xf` -- the same field `vaDeleteMaster` reaches with `(uid >> 0x18) & 0xf`
 * and `vaGetMaster` with `(uid >> 0x16) & 0x3c`. Three functions, three spellings of one
 * extraction.
 *
 * ## Two callbacks, the second optional
 *
 * `initCallback` always; `createImmediateCallback` only when `callUpdateNow` is non-zero.
 * Both come from a table the master already carries, so the free-list node is not blank --
 * it retains its callback table across recycling.
 */
void *vaCreateMaster_Metropolis(unsigned char *object, int callUpdateNow)
{
    unsigned int family = object[3] & 0xF;
    void **activeList = &guberMasterActiveListByFamily_Metropolis[family];
    unsigned char *master = (unsigned char *)guberMasterFreeListByFamily_Metropolis[family];
    unsigned char *successor;
    unsigned char *callbacks;

    if (master == 0) {
        return 0;
    }

    successor = *(unsigned char **)(master + MASTER_NEXT);
    guberMasterFreeListByFamily_Metropolis[family] = successor;
    *(void **)(successor + MASTER_PREV) = 0;      /* unchecked -- see the note */

    *(void **)(master + MASTER_PREV) = 0;
    *(void **)(master + MASTER_NEXT) = *activeList;
    if (*activeList != 0) {
        *(void **)((unsigned char *)*activeList + MASTER_PREV) = master;
    }
    *activeList = master;
    *(int *)(master + MASTER_UID) = *(int *)object;

    callbacks = *(unsigned char **)(master + MASTER_CALLBACK);
    (*(void (**)(void *))(callbacks + 0x00))(master);
    if (callUpdateNow != 0) {
        (*(void (**)(void *))(callbacks + 0x04))(master);
    }
    return master;
}

/* vaGuberEventCreate  50 instructions
 * contract : (unsigned char *object, int eventId, int delay, int duration) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE HEADER IS WRITTEN THREE TIMES FROM THE SAME STALE VALUE
 *
 *     uVar1 = event->header;                              -- read once
 *     event->header = uVar1 & 0xfffffff0 | kind;
 *     event->header = uVar1 & 0xfffffc00 | kind;
 *     event->header = uVar1 & 0xffffe000 | kind | (nibble & 7) << 10;
 *
 * Each store re-derives from the original `uVar1` rather than from the previous store, so the
 * first two are entirely dead -- only the third survives. Three stores, two masks computed
 * and thrown away.
 *
 * That also fixes the field layout: bits 0-3 are the kind, bits 10-12 carry the local uid
 * nibble, and the widening masks show the field being extended twice during development.
 *
 * ## The target uid is loaded between the first and second header stores
 *
 * `iVar2 = *(int *)object` sits in the middle of the dead sequence, which is presumably why
 * the compiler kept the stores apart instead of folding them.
 *
 * ## The route is -1 and the queued flag is 1 at creation
 *
 * So a fresh event is queued-and-unaddressed; the sender fills the route later.
 */
void *vaGuberEventCreate_Metropolis(unsigned char *object, int eventId, int delay,
                                    int duration)
{
    unsigned char *event = (unsigned char *)guberEventAlloc_Metropolis();
    unsigned int header = *(unsigned int *)(event + EVENT_HEADER);
    unsigned int kind = eventId & 0xF;
    int target;

    *(unsigned int *)(event + EVENT_HEADER) = (header & 0xFFFFFFF0) | kind;
    target = *(int *)object;
    *(unsigned int *)(event + EVENT_HEADER) = (header & 0xFFFFFC00) | kind;
    *(int *)(event + EVENT_TARGET) = target;

    *(int *)(event + EVENT_CURSOR) = 0;
    *(int *)(event + EVENT_ROUTE) = -1;
    *(int *)(event + EVENT_QUEUED) = 1;
    *(unsigned int *)(event + EVENT_HEADER) =
        (header & 0xFFFFE000) | kind | ((g_localUidNibble & 7) << 10);

    guberEventSetTiming_Metropolis(event, delay, duration);
    return event;
}

/* vaSoundPlayByOClassFunc  48 instructions
 * contract : (int soundIndex, unsigned int flags, void *owner, int oClass) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The oclass-addressed twin of `vaSoundMobyPlayFunc`, sharing its registration tail.
 *
 * ## THE REGISTRATION SLOT AT `+0x1fe2a8` HOLDS THE OCLASS HERE AND -1 THERE
 *
 * `vaSoundMobyPlayFunc` writes `-1`; this writes the oclass it was given. So that word is
 * "which class asked for this sound, or -1 for a moby-addressed play" -- one field, two
 * meanings, distinguished by which entry point ran.
 *
 * ## The bound test is `index < count`, the opposite sense of its twin
 *
 * The moby version guards with `count <= index` and declines; this one guards with
 * `index < count` and proceeds. Same comparison, mirrored, and both widen the byte count to
 * 64 bits so a negative index passes in *both*.
 *
 * ## The class pointer is fetched by a two-level table walk with no null check on the first
 *
 * `mobyClassByMClass[mobyMClassByOClass[oClass]]` -- an oclass mapping to mclass `0xff`
 * indexes the class table at 255 rather than being rejected, which is what
 * `vaGetMobyFunctionsByOClass` explicitly guards against.
 */
int vaSoundPlayByOClassFunc_Metropolis(int soundIndex, unsigned int flags, void *owner,
                                       int oClass)
{
    unsigned char *cls = (unsigned char *)
        mobyClassByMClass_Metropolis[mobyMClassByOClass_Metropolis[oClass]];
    int handle;

    if (cls == 0) {
        return -1;
    }
    if (*(int *)(cls + 0x28) == 0) {
        return -1;
    }
    if (!((long long)soundIndex < (long long)cls[0xD])) {
        return -1;
    }

    handle = (int)vaSoundPlayFunc_Metropolis(*(int *)(cls + 0x28) + soundIndex * 0x20,
                                             flags, owner, 0);
    if (handle < 0) {
        return handle;
    }
    {
        int slot = handle * 0x80;

        *(int *)(slot + 0x1FE2A8) = oClass;
        *(void **)(slot + 0x1FE27C) = owner;
        *(short *)(slot + 0x1FE26A) = (short)soundIndex;
    }
    return handle;
}

/* vaClearLayer  36 instructions
 * contract : (int *group, unsigned int layerId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## SIXTEEN ITERATIONS THAT DISCARD EVERY RESULT
 *
 *     i = 0xf;
 *     do {
 *         i--;
 *         groupIndex = uiGetGroupIndex(group);
 *         iterator   = uiGetWidgetIdScanIterator(groupIndex);
 *         uiWidgetIdScanAdvanceRange(iterator);
 *     } while (-1 < i);
 *
 * Nothing produced is stored, and the two lookups are recomputed identically every pass since
 * `group` never changes. Either the three calls have side effects that make the repetition
 * meaningful, or this is sixteen rounds of dead work. Reproduce it.
 *
 * ## The release is guarded by a test the store makes irrelevant
 *
 * `if (slot == 0) slot = 0; else { release(slot); slot = 0; }` -- the null arm assigns zero to
 * something already zero. Two arms, one outcome, one extra store.
 *
 * ## The bound is 0x23 layers, tested unsigned
 *
 * A negative `layerId` therefore passes as a large unsigned and is rejected, which is why
 * there is no separate sign check.
 */
int vaClearLayer_Metropolis(int *group, unsigned int layerId)
{
    void **slot;
    int i;

    if (layerId >= LAYER_COUNT) {
        return 0;
    }
    slot = (void **)((int)layerId * 4 + *group + LAYER_SLOT_BASE);
    if (*slot == 0) {
        *slot = 0;
    } else {
        uiReleaseRefCountedObject_Metropolis(*slot);
        *slot = 0;
    }

    i = 0xF;
    do {
        int groupIndex = uiGetGroupIndex_Metropolis(group);
        void *iterator = uiGetWidgetIdScanIterator_Metropolis(groupIndex);

        i--;
        uiWidgetIdScanAdvanceRange_Metropolis(iterator);
    } while (i > -1);

    return 1;
}

/* vaSetLayer  54 instructions
 * contract : (int *group, unsigned int layerId, int widgetId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE RELEASE PATH IS UNREACHABLE BECAUSE THE SLOT WAS JUST PROVED NULL
 *
 * The whole body runs only under `if (slot == 0)`, and inside it the assignment is still
 * written as `if (slot == 0) slot = obj; else { release(slot); slot = obj; }`. The else can
 * never be taken. Presumably the store was factored out of a shared helper -- the identical
 * pair appears in `vaClearLayer`, where it *can* fire.
 *
 * ## An occupied layer returns 0 without touching anything
 *
 * There is no replace semantics: setting a layer that already holds a widget fails silently.
 * The caller has to clear it first.
 *
 * ## The widget is type-checked through the same vtable slot as the widget setters
 *
 * `widget->vtable[0x10](widget, g_widgetTypeTag)`, exactly as in `vaWidgetSetVisible`.
 */
int vaSetLayer_Metropolis(int *group, unsigned int layerId, int widgetId)
{
    void **slot;
    void *widget;

    if (layerId >= LAYER_COUNT) {
        return 0;
    }
    slot = (void **)((int)layerId * 4 + *group + LAYER_SLOT_BASE);
    if (*slot != 0) {
        return 0;
    }

    widget = uiFindWidgetByIdInGroup_Metropolis(group, widgetId);
    if (widget == 0
        || (*(int (**)(void *, void *))(*(unsigned char **)((unsigned char *)widget + 8)
                                        + 0x10))(widget, g_widgetTypeTag) == 0) {
        return 0;
    }

    if (*slot == 0) {
        *slot = widget;
    } else {
        uiReleaseRefCountedObject_Metropolis(*slot);
        *slot = widget;
    }
    uiRetainRefCountedObject_Metropolis(widget);
    return 1;
}

/* vaAddFrameToContainer  55 instructions
 * contract : (int containerId, int childId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE ADD IS DISPATCHED THROUGH A PROPERTY TABLE, NOT CALLED DIRECTLY
 *
 * The container's vtable slot `0xc` yields a key, that key is looked up in a property table
 * at `0x2f6938`, and the *result of the lookup* is called as the add function. So a container
 * type without a registered handler returns 0 rather than faulting -- which is how
 * `vaAddTwoFramesToContainer` and friends can report partial failure.
 *
 * ## It type-checks against a different tag than the widget setters
 *
 * `g_frameWidgetTypeTag` (`0x245d88`) here, `g_widgetTypeTag` (`0x245df0`) there. Frames and
 * widgets are distinct types sharing one vtable slot for the check.
 */
int vaAddFrameToContainer_Metropolis(int containerId, int childId)
{
    void *engine = vaEngine_Metropolis;
    void *container;
    int key;
    int (*handler)(void *, int);

    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    container = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    container = uiFindWidgetByIdInGroup_Metropolis(container, containerId);

    if (container == 0
        || (*(int (**)(void *, void *))(*(unsigned char **)((unsigned char *)container + 8)
                                        + 0x10))(container, g_frameWidgetTypeTag) == 0) {
        return 0;
    }

    key = (*(int (**)(void *))(*(unsigned char **)((unsigned char *)container + 8)
                               + 0x0C))(container);
    handler = (int (*)(void *, int))
        uiPropertyTableFindOrInsertColorSetHandler_Metropolis(g_uiPropertyTable, key);
    if (handler == 0) {
        return 0;
    }
    return (*handler)(container, childId);
}
