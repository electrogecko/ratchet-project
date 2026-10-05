/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiInitMenuHandle */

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

