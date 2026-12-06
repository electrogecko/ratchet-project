/* Four-player pause-menu handle arrays (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *uiInitMenuHandle_Metropolis(
    void *handle, void *enter, void *exit, void *update, void *preRender, void *postRender);

#define DECLARE_PAUSE_HANDLE_FAMILY(prefix) \
    extern unsigned char prefix##0[]; extern int prefix##0##Initialized; \
    extern unsigned char prefix##1[]; extern int prefix##1##Initialized; \
    extern unsigned char prefix##2[]; extern int prefix##2##Initialized; \
    extern unsigned char prefix##3[]; extern int prefix##3##Initialized

DECLARE_PAUSE_HANDLE_FAMILY(g_uiPlayerPauseRootMenuHandle_Metropolis_);
DECLARE_PAUSE_HANDLE_FAMILY(g_uiPlayerPauseVisualMenuHandle_Metropolis_);
DECLARE_PAUSE_HANDLE_FAMILY(g_uiPlayerPauseOptionsMenuHandle_Metropolis_);
DECLARE_PAUSE_HANDLE_FAMILY(g_uiPlayerPauseControlsMenuHandle_Metropolis_);

#define INIT_PAUSE_HANDLE(prefix, index, enter, exit, update, pre, post) \
    do { \
        if (prefix##index##Initialized == 0) { \
            uiInitMenuHandle_Metropolis(prefix##index, enter, exit, update, pre, post); \
            prefix##index##Initialized = 1; \
        } \
    } while (0)

#define INIT_PAUSE_FAMILY(prefix, enter, exit, update, pre, post) \
    INIT_PAUSE_HANDLE(prefix, 0, enter, exit, update, pre, post); \
    INIT_PAUSE_HANDLE(prefix, 1, enter, exit, update, pre, post); \
    INIT_PAUSE_HANDLE(prefix, 2, enter, exit, update, pre, post); \
    INIT_PAUSE_HANDLE(prefix, 3, enter, exit, update, pre, post)

#define RETURN_PAUSE_HANDLE(prefix, playerIndex) \
    do { \
        void *handles[4]; \
        handles[0] = prefix##0; \
        handles[1] = prefix##1; \
        handles[2] = prefix##2; \
        handles[3] = prefix##3; \
        return handles[playerIndex]; \
    } while (0)

/* uiGetPlayerPauseRootMenuHandle_Metropolis  88 instructions
 * proposed : uiGetPlayerPauseRootMenuHandle  == uiGetPlayerPauseRootMenuHandle_Metropolis 0x4a8ad8
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex indexes a four-entry stack table without a bound
 * evidence : handles 0x248ca8/c8/e8/d08 use callbacks 0x4a8278, 0x4a8aa0,
 *            0x4a87b0, 0x4a8ac8, and 0x4a8ad0 in menu-handle ABI order
 */
void *uiGetPlayerPauseRootMenuHandle_Metropolis(int playerIndex)
{
    INIT_PAUSE_FAMILY(g_uiPlayerPauseRootMenuHandle_Metropolis_,
        (void *)0x004a8278, (void *)0x004a8aa0, (void *)0x004a87b0,
        (void *)0x004a8ac8, (void *)0x004a8ad0);
    RETURN_PAUSE_HANDLE(g_uiPlayerPauseRootMenuHandle_Metropolis_, playerIndex);
}

/* uiGetPlayerPauseVisualMenuHandle_Metropolis  88 instructions
 * proposed : uiGetPlayerPauseVisualMenuHandle  == uiGetPlayerPauseVisualMenuHandle_Metropolis 0x4aa430
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : handles 0x248d28/48/68/88 use callbacks 0x4a8ca8, 0x4a9448,
 *            0x4a90a0, 0x4a9488, and 0x4a9490
 */
void *uiGetPlayerPauseVisualMenuHandle_Metropolis(int playerIndex)
{
    INIT_PAUSE_FAMILY(g_uiPlayerPauseVisualMenuHandle_Metropolis_,
        (void *)0x004a8ca8, (void *)0x004a9448, (void *)0x004a90a0,
        (void *)0x004a9488, (void *)0x004a9490);
    RETURN_PAUSE_HANDLE(g_uiPlayerPauseVisualMenuHandle_Metropolis_, playerIndex);
}

/* uiGetPlayerPauseOptionsMenuHandle_Metropolis  88 instructions
 * proposed : uiGetPlayerPauseOptionsMenuHandle  == uiGetPlayerPauseOptionsMenuHandle_Metropolis 0x4aa888
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : handles 0x248dc0/e0/e00/e20 use callbacks 0x4aa9e8, 0x4aade8,
 *            0x4aac70, 0x4aae68, and 0x4aae70
 */
void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int playerIndex)
{
    INIT_PAUSE_FAMILY(g_uiPlayerPauseOptionsMenuHandle_Metropolis_,
        (void *)0x004aa9e8, (void *)0x004aade8, (void *)0x004aac70,
        (void *)0x004aae68, (void *)0x004aae70);
    RETURN_PAUSE_HANDLE(g_uiPlayerPauseOptionsMenuHandle_Metropolis_, playerIndex);
}

/* uiGetPlayerPauseControlsMenuHandle_Metropolis  88 instructions
 * proposed : uiGetPlayerPauseControlsMenuHandle  == uiGetPlayerPauseControlsMenuHandle_Metropolis 0x4adb58
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : handles 0x248e68/88/ea8/ec8 use callbacks 0x4adcb8, 0x4ae2d0,
 *            0x4ae188, 0x4ae310, and 0x4ae318
 */
void *uiGetPlayerPauseControlsMenuHandle_Metropolis(int playerIndex)
{
    INIT_PAUSE_FAMILY(g_uiPlayerPauseControlsMenuHandle_Metropolis_,
        (void *)0x004adcb8, (void *)0x004ae2d0, (void *)0x004ae188,
        (void *)0x004ae310, (void *)0x004ae318);
    RETURN_PAUSE_HANDLE(g_uiPlayerPauseControlsMenuHandle_Metropolis_, playerIndex);
}
