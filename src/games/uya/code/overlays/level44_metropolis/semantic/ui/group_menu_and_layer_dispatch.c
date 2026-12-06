/* UI group menu state transitions, layer dispatch, and handle queueing (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int uiGetMenuHandleState_Metropolis(void *handle);
extern void uiSetMenuHandleState_Metropolis(void *handle, int state);
extern void uiInvokeMenuEnterCallback_Metropolis(void *handle);
extern void uiInvokeMenuExitCallback_Metropolis(void *handle);
extern void uiInvokeMenuUpdateCallback_Metropolis(void *handle);
extern void uiInvokeMenuPreRenderCallback_Metropolis(void *handle);
extern void uiInvokeMenuPostRenderCallback_Metropolis(void *handle);
extern int uiWidgetDispatchMeasure_Metropolis(void *widget, void *rect);
extern void uiWidgetDispatchDraw_Metropolis(void *widget, void *drawContext);
extern int uiGetGroupActiveMenuSlot_Metropolis(void *group);

#define GROUP_DATA(group) (*(unsigned char **)(group))
#define GROUP_CURRENT_MENU(data, slot) (*(void **)((data) + 0x0dc + (slot) * 4))
#define GROUP_PENDING_MENU(data, slot) (*(void **)((data) + 0x11c + (slot) * 4))
#define GROUP_LAYER(data, layer) (*(void **)((data) + 0x050 + (layer) * 4))
#define GROUP_CANCEL_PENDING(data, slot) (*((unsigned char *)(data) + 0x1ac + (slot)))
#define GROUP_ACTIVE_MENU(data) (*(int *)((data) + 0x1bc))
#define GROUP_DRAW_DELAY(data) (*(int *)((data) + 0x41d8))

/* uiUpdateGroupMenusAndLayers_Metropolis  104 instructions
 * proposed : uiUpdateGroupMenusAndLayers  == uiUpdateGroupMenusAndLayers_Metropolis 0x4d3990
 * contract : (void *group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbacks may mutate the same arrays; retail reloads the group data and current
 *            slot after each call, so callback writes participate immediately
 * evidence : processes sixteen menu slots through exit/queue-cancel/enter/update transitions,
 *            resets active slot to -1, then measures all 35 nonnull layers
 */
void uiUpdateGroupMenusAndLayers_Metropolis(void *group)
{
    int slot;
    int layer;

    for (slot = 0; slot < 16; slot++) {
        unsigned char *data = GROUP_DATA(group);
        void *current;

        GROUP_ACTIVE_MENU(data) = slot;
        current = GROUP_CURRENT_MENU(data, slot);
        if (current != 0 && uiGetMenuHandleState_Metropolis(current) == 0) {
            uiInvokeMenuExitCallback_Metropolis(current);
            data = GROUP_DATA(group);
            GROUP_CURRENT_MENU(data, slot) = 0;
        }

        data = GROUP_DATA(group);
        if (GROUP_PENDING_MENU(data, slot) != 0 || GROUP_CANCEL_PENDING(data, slot) != 0) {
            if (GROUP_CURRENT_MENU(data, slot) == 0) {
                if (GROUP_CANCEL_PENDING(data, slot) != 0) {
                    GROUP_PENDING_MENU(data, slot) = 0;
                    data = GROUP_DATA(group);
                    GROUP_CANCEL_PENDING(data, slot) = 0;
                } else {
                    GROUP_CURRENT_MENU(data, slot) = GROUP_PENDING_MENU(data, slot);
                    current = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
                    uiInvokeMenuEnterCallback_Metropolis(current);
                    current = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
                    uiSetMenuHandleState_Metropolis(current, 1);
                    data = GROUP_DATA(group);
                    GROUP_PENDING_MENU(data, slot) = 0;
                }
            }
        }

        data = GROUP_DATA(group);
        current = GROUP_CURRENT_MENU(data, slot);
        if (current != 0 && uiGetMenuHandleState_Metropolis(current) == 1) {
            current = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
            uiInvokeMenuUpdateCallback_Metropolis(current);
        }
    }

    GROUP_ACTIVE_MENU(GROUP_DATA(group)) = -1;
    for (layer = 0; layer < 35; layer++) {
        unsigned char *data = GROUP_DATA(group);
        void *widget = GROUP_LAYER(data, layer);
        if (widget != 0) {
            (void)uiWidgetDispatchMeasure_Metropolis(widget, data);
        }
    }
}

/* uiRenderGroupMenusAndLayers_Metropolis  82 instructions
 * proposed : uiRenderGroupMenusAndLayers  == uiRenderGroupMenusAndLayers_Metropolis 0x4d3b30
 * contract : (void *group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : menu callbacks can replace group data or handles; retail reloads after calls
 * evidence : invokes pre-render on sixteen active handles, either decrements +0x41d8 or draws
 *            35 layers, invokes post-render on active handles, and finishes with active slot -1
 */
void uiRenderGroupMenusAndLayers_Metropolis(void *group)
{
    int slot;
    int layer;
    unsigned char *data;

    for (slot = 0; slot < 16; slot++) {
        void *handle;
        data = GROUP_DATA(group);
        GROUP_ACTIVE_MENU(data) = slot;
        handle = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
        if (handle != 0 && uiGetMenuHandleState_Metropolis(handle) == 1) {
            handle = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
            uiInvokeMenuPreRenderCallback_Metropolis(handle);
        }
    }

    data = GROUP_DATA(group);
    if (GROUP_DRAW_DELAY(data) > 0) {
        GROUP_DRAW_DELAY(data)--;
    } else {
        GROUP_ACTIVE_MENU(data) = -1;
        for (layer = 0; layer < 35; layer++) {
            data = GROUP_DATA(group);
            if (GROUP_LAYER(data, layer) != 0) {
                uiWidgetDispatchDraw_Metropolis(GROUP_LAYER(data, layer), data);
            }
        }
    }

    for (slot = 0; slot < 16; slot++) {
        void *handle;
        data = GROUP_DATA(group);
        GROUP_ACTIVE_MENU(data) = slot;
        handle = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
        if (handle != 0 && uiGetMenuHandleState_Metropolis(handle) == 1) {
            handle = GROUP_CURRENT_MENU(GROUP_DATA(group), slot);
            uiInvokeMenuPostRenderCallback_Metropolis(handle);
        }
    }
    GROUP_ACTIVE_MENU(GROUP_DATA(group)) = -1;
}

/* uiQueueHandleInGroup_Metropolis  45 instructions
 * proposed : uiQueueHandleInGroup  == uiQueueHandleInGroup_Metropolis 0x4d3c78
 * contract : (void *group, void *handle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : handle is dereferenced before validation; cancel-pending bytes are ignored
 * evidence : only state-zero handles are accepted; returns the first of sixteen slots whose
 *            current and pending words are both null, otherwise -1
 */
int uiQueueHandleInGroup_Metropolis(void *group, void *handle)
{
    int slot;

    if (uiGetMenuHandleState_Metropolis(handle) != 0) {
        return -1;
    }
    for (slot = 0; slot < 16; slot++) {
        unsigned char *data = GROUP_DATA(group);
        if (GROUP_CURRENT_MENU(data, slot) == 0 && GROUP_PENDING_MENU(data, slot) == 0) {
            GROUP_PENDING_MENU(data, slot) = handle;
            return slot;
        }
    }
    return -1;
}

/* uiQueueHandleInActiveSlot_Metropolis  29 instructions
 * proposed : uiQueueHandleInActiveSlot  == uiQueueHandleInActiveSlot_Metropolis 0x4d3d30
 * contract : (void *group, void *handle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nonnegative active indices are not upper-bounded; handle state is not checked
 * evidence : stores into active slot's pending word only when that word and cancel byte are zero
 */
int uiQueueHandleInActiveSlot_Metropolis(void *group, void *handle)
{
    int slot = uiGetGroupActiveMenuSlot_Metropolis(group);
    unsigned char *data;

    if (slot < 0) {
        return 0;
    }
    data = GROUP_DATA(group);
    if (GROUP_PENDING_MENU(data, slot) != 0 || GROUP_CANCEL_PENDING(data, slot) != 0) {
        return 0;
    }
    GROUP_PENDING_MENU(data, slot) = handle;
    return 1;
}
