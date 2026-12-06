/* Menu-handle callback ABI, pause state, and active-group queue wrappers (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char vaEngine_Metropolis[]; /* 0x2493d0; state pointer at +4 */

extern void uiClearMenuHandleState_Metropolis(void *handle);
extern int uiGetMenuHandleState_Metropolis(void *handle);
extern void uiSetMenuHandleState_Metropolis(void *handle, int state);
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern int uiQueueHandleInActiveSlot_Metropolis(void *group, void *handle);
extern int uiQueueHandleInGroup_Metropolis(void *group, void *handle);

#define ENGINE_STATE(engine) (*(void **)((unsigned char *)(engine) + 0x04))

/* uiInitMenuHandle_Metropolis  15 instructions
 * proposed : uiInitMenuHandle  == uiInitMenuHandle_Metropolis 0x4d49d8
 * contract : (void *handle, void *enter, void *exit, void *update,
 *             void *preRender, void *postRender) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : objdump preserves callback five in t0 and callback six in t1; stores callbacks
 *            at +4..+0x14, clears state +0, and returns the handle
 */
void *uiInitMenuHandle_Metropolis(
    void *handle,
    void *enterCallback,
    void *exitCallback,
    void *updateCallback,
    void *preRenderCallback,
    void *postRenderCallback)
{
    unsigned char *bytes = handle;
    *(void **)(bytes + 0x04) = enterCallback;
    *(void **)(bytes + 0x08) = exitCallback;
    *(void **)(bytes + 0x0c) = updateCallback;
    *(void **)(bytes + 0x10) = preRenderCallback;
    *(void **)(bytes + 0x14) = postRenderCallback;
    uiClearMenuHandleState_Metropolis(handle);
    return handle;
}

/* uiPauseMenuHandle_Metropolis  16 instructions
 * proposed : uiPauseMenuHandle  == uiPauseMenuHandle_Metropolis 0x4d4a30
 * contract : (void *handle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : changes state 1 to state 2 and returns one; every other state is unchanged and
 *            returns zero
 */
int uiPauseMenuHandle_Metropolis(void *handle)
{
    if (uiGetMenuHandleState_Metropolis(handle) != 1) {
        return 0;
    }
    uiSetMenuHandleState_Metropolis(handle, 2);
    return 1;
}

/* uiResumePausedMenuHandle_Metropolis  16 instructions
 * proposed : uiResumePausedMenuHandle  == uiResumePausedMenuHandle_Metropolis 0x4d4a70
 * contract : (void *handle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : changes state 2 to state 1 and returns one; every other state is unchanged and
 *            returns zero
 */
int uiResumePausedMenuHandle_Metropolis(void *handle)
{
    if (uiGetMenuHandleState_Metropolis(handle) != 2) {
        return 0;
    }
    uiSetMenuHandleState_Metropolis(handle, 1);
    return 1;
}

/* uiQueueHandleInActiveGroupSlot_Metropolis  27 instructions
 * proposed : uiQueueHandleInActiveGroupSlot  == uiQueueHandleInActiveGroupSlot_Metropolis 0x4d5f50
 * contract : (void *handle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes the engine, resolves its selected group, returns zero for a
 *            null group, otherwise forwards to active-slot queueing
 */
int uiQueueHandleInActiveGroupSlot_Metropolis(void *handle)
{
    void *engine = vaEngine_Metropolis;
    void *group;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    group = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    if (group == 0) {
        return 0;
    }
    return uiQueueHandleInActiveSlot_Metropolis(group, handle);
}

/* uiQueueHandleInActiveGroup_Metropolis  27 instructions
 * proposed : uiQueueHandleInActiveGroup  == uiQueueHandleInActiveGroup_Metropolis 0x4d5fc8
 * contract : (void *handle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes the engine, resolves its selected group, returns -1 for a null
 *            group, otherwise forwards to first-free-slot queueing
 */
int uiQueueHandleInActiveGroup_Metropolis(void *handle)
{
    void *engine = vaEngine_Metropolis;
    void *group;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    group = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    if (group == 0) {
        return -1;
    }
    return uiQueueHandleInGroup_Metropolis(group, handle);
}
