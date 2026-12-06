/* UI engine current-group selection, update, and render orchestration (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_2493D0[]; /* canonical linker symbol; state pointer at +4 */
extern unsigned char g_uiGroupUpdateSuppressed_Metropolis; /* %gp_rel -18971, 0x243725 */
extern unsigned char g_uiGroupRenderSuppressed_Metropolis; /* %gp_rel -18970, 0x243726 */
extern int g_hudSuppressOneFrame;            /* 0x248398; shared render/HUD flag */
extern int g_renderMenuFadeActive;           /* 0x24805c */

extern void *uiInitEngineState_Metropolis(void);
extern int uiEngineIsLocked_Metropolis(void *engine);
extern void uiUpdateGroupMenusAndLayers_Metropolis(void *group);
extern void uiRenderGroupMenusAndLayers_Metropolis(void *group);
extern void uiEnginePushRenderState_Metropolis(void);
extern void uiEnginePopRenderState_Metropolis(void);
extern void guiSetWideScaleFlag_Metropolis(int flag);
extern void *uiGetWidgetIdScanIterator_Metropolis(int groupIndex);
extern int uiWidgetIdScanAdvance_Metropolis(void *iterator, int stepCount);

#define ENGINE_STATE(engine) (*(unsigned char **)((unsigned char *)(engine) + 4))
#define GROUP_SLOT(state, index) (*(void **)((state) + (index) * 4))
#define CURRENT_GROUP_INDEX(state) (*(int *)((state) + 0x14))

/*
 * ## THE RETAIL BOUND OVERLAPS ENGINE METADATA
 *
 * Initialization clears five group-pointer words at state offsets 0x00..0x10, then writes
 * the current index at 0x14 and clears two allocator pointers at 0x18..0x1c. Selection
 * nevertheless accepts any unsigned index below 8 and tests `state[index]`. Indices 5, 6,
 * and 7 therefore alias the current-index word and first two allocator pointers. Observed
 * callers select 0..4; the wider retail check is preserved as a real corruption hazard.
 */

/* uiEngineUpdateCurrentGroup_Metropolis  14 instructions
 * proposed : uiEngineUpdateCurrentGroup  == uiEngineUpdateCurrentGroup_Metropolis 0x4d4480
 * contract : (void *engine) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : engine state is dereferenced without a null check; the selected slot may alias
 *            metadata for indices 5..7
 * evidence : the selected slot is read through state+0x14 and passed to the group menu/layer
 *            update routine only when nonnull
 */
void uiEngineUpdateCurrentGroup_Metropolis(void *engine)
{
    unsigned char *state = ENGINE_STATE(engine);
    void *group = GROUP_SLOT(state, CURRENT_GROUP_INDEX(state));

    if (group != 0) {
        uiUpdateGroupMenusAndLayers_Metropolis(group);
    }
}

/* uiEngineRenderCurrentGroup_Metropolis  20 instructions
 * proposed : uiEngineRenderCurrentGroup  == uiEngineRenderCurrentGroup_Metropolis 0x4d45d8
 * contract : (void *engine) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : engine state is assumed initialized
 * evidence : render state is pushed and popped unconditionally around the same current-slot
 *            lookup used by the update helper
 */
void uiEngineRenderCurrentGroup_Metropolis(void *engine)
{
    unsigned char *state;
    void *group;

    uiEnginePushRenderState_Metropolis();
    state = ENGINE_STATE(engine);
    group = GROUP_SLOT(state, CURRENT_GROUP_INDEX(state));
    if (group != 0) {
        uiRenderGroupMenusAndLayers_Metropolis(group);
    }
    uiEnginePopRenderState_Metropolis();
}

/* uiGetEngineCurrentGroupIndex_Metropolis  7 instructions
 * proposed : uiGetEngineCurrentGroupIndex  == uiGetEngineCurrentGroupIndex_Metropolis 0x4d4800
 * contract : (void *engine) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : returns -1 for a null state pointer, otherwise the word at state+0x14 used by
 *            both current-group dispatch helpers
 */
int uiGetEngineCurrentGroupIndex_Metropolis(void *engine)
{
    unsigned char *state = ENGINE_STATE(engine);
    return state != 0 ? CURRENT_GROUP_INDEX(state) : -1;
}

/* uiGetEngineCurrentGroupHandle_Metropolis  9 instructions
 * proposed : uiGetEngineCurrentGroupHandle  == uiGetEngineCurrentGroupHandle_Metropolis 0x4d4820
 * contract : (void *engine) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the stored current index is not range-checked
 * evidence : active-group wrappers use the returned selected slot as their group argument;
 *            null engine state returns null
 */
void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine)
{
    unsigned char *state = ENGINE_STATE(engine);
    if (state == 0) {
        return 0;
    }
    return GROUP_SLOT(state, CURRENT_GROUP_INDEX(state));
}

/* uiSetEngineCurrentGroupIndex_Metropolis  26 instructions
 * proposed : uiSetEngineCurrentGroupIndex  == uiSetEngineCurrentGroupIndex_Metropolis 0x4d4848
 * contract : (void *engine, int groupIndex) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the unsigned <8 test admits metadata-aliasing indices 5..7
 * evidence : the function rejects locked/null engines, out-of-range indices, and null slots,
 *            then stores the accepted index at state+0x14 and returns normalized 1
 */
int uiSetEngineCurrentGroupIndex_Metropolis(void *engine, int groupIndex)
{
    unsigned char *state;

    if (uiEngineIsLocked_Metropolis(engine)) {
        return 0;
    }
    state = ENGINE_STATE(engine);
    if (state == 0 || (unsigned int)groupIndex >= 8 ||
        GROUP_SLOT(state, groupIndex) == 0) {
        return 0;
    }
    CURRENT_GROUP_INDEX(state) = groupIndex;
    return 1;
}

/* uiSelectActiveGroup_Metropolis  18 instructions
 * proposed : uiSelectActiveGroup  == uiSelectActiveGroup_Metropolis 0x4d5e48
 * contract : (int groupIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : initializes the singleton engine on demand and forwards the index to the
 *            checked setter; callers use it to select the group for subsequent HUD work
 *
 * The setter's success result is deliberately discarded.
 */
void uiSelectActiveGroup_Metropolis(int groupIndex)
{
    void *engine = D_2493D0;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    (void)uiSetEngineCurrentGroupIndex_Metropolis(engine, groupIndex);
}

/* uiGetActiveGroupIndex_Metropolis  14 instructions
 * proposed : uiGetActiveGroupIndex  == uiGetActiveGroupIndex_Metropolis 0x4d5e90
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : performs the singleton lazy-init counterpart to `uiSelectActiveGroup`, then
 *            returns the checked current-index getter
 */
int uiGetActiveGroupIndex_Metropolis(void)
{
    void *engine = D_2493D0;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    return uiGetEngineCurrentGroupIndex_Metropolis(engine);
}

/* uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis  23 instructions
 * proposed : uiEngineUpdateSelectedGroupAndScanWidgets  == uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis 0x49b0c8
 * contract : (int groupIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selection failure is ignored, so update/scan can continue on the old group
 * evidence : gameplay's reconstructed mode update supplies the selected group; the routine
 *            selects it, updates current menus/layers, then advances iterator zero by 0x14
 */
void uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(int groupIndex)
{
    void *engine;
    void *iterator;

    if (g_uiGroupUpdateSuppressed_Metropolis != 0) {
        return;
    }
    uiSelectActiveGroup_Metropolis(groupIndex);
    engine = D_2493D0;
    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineUpdateCurrentGroup_Metropolis(engine);
    iterator = uiGetWidgetIdScanIterator_Metropolis(0);
    (void)uiWidgetIdScanAdvance_Metropolis(iterator, 0x14);
}

/* uiEngineRenderSelectedGroup_Metropolis  46 instructions
 * proposed : uiEngineRenderSelectedGroup  == uiEngineRenderSelectedGroup_Metropolis 0x49b198
 * contract : (int groupIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : failed selection is ignored and renders the previously selected group
 * evidence : reconstructed frame rendering supplies the selected UI group; shared HUD notes
 *            pin the one-shot suppress and menu-fade guards at 0x248398/0x24805c
 *
 * ## WIDE SCALE IS SET EVEN WHEN THE UI-SPECIFIC RENDER GUARD BLOCKS DRAWING
 *
 * The two global frame guards run first. If either is set, 0x248398 is cleared and nothing
 * else happens. Otherwise wide-scale flag 1 is published before the byte at 0x243726 is
 * checked, so a byte-suppressed render still changes GUI scale state.
 *
 * ## THE ENGINE LAZY-INIT CHECK IS DUPLICATED
 *
 * Retail rebuilds the singleton pointer and checks state once before selection and again
 * before rendering. Both copies are retained; selection failure does not prevent rendering.
 */
void uiEngineRenderSelectedGroup_Metropolis(int groupIndex)
{
    void *engine;

    if (g_hudSuppressOneFrame != 0 || g_renderMenuFadeActive != 0) {
        g_hudSuppressOneFrame = 0;
        return;
    }

    guiSetWideScaleFlag_Metropolis(1);
    if (g_uiGroupRenderSuppressed_Metropolis != 0) {
        return;
    }

    engine = D_2493D0;
    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    (void)uiSetEngineCurrentGroupIndex_Metropolis(engine, groupIndex);

    engine = D_2493D0;
    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineRenderCurrentGroup_Metropolis(engine);
}
