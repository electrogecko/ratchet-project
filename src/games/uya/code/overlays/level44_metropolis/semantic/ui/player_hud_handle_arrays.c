/* Four-player HUD menu-handle arrays (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *uiInitMenuHandle_Metropolis(
    void *handle, void *enter, void *exit, void *update, void *preRender, void *postRender);

#define DECLARE_HANDLE_FAMILY(prefix, base0, base1, base2, base3) \
    extern unsigned char prefix##0[]; extern int prefix##0##Initialized; \
    extern unsigned char prefix##1[]; extern int prefix##1##Initialized; \
    extern unsigned char prefix##2[]; extern int prefix##2##Initialized; \
    extern unsigned char prefix##3[]; extern int prefix##3##Initialized

DECLARE_HANDLE_FAMILY(g_uiPlayerPercentHudHandle_Metropolis_, 0, 0, 0, 0);
DECLARE_HANDLE_FAMILY(g_uiPlayerStatusHudHandle_Metropolis_, 0, 0, 0, 0);
DECLARE_HANDLE_FAMILY(g_uiRadarHudHandle_Metropolis_, 0, 0, 0, 0);
DECLARE_HANDLE_FAMILY(g_uiPlayerRosterHudHandle_Metropolis_, 0, 0, 0, 0);
DECLARE_HANDLE_FAMILY(g_uiPlayerScoreHudHandle_Metropolis_, 0, 0, 0, 0);

#define INIT_PLAYER_HANDLE(prefix, index, enter, exit, update) \
    do { \
        if (prefix##index##Initialized == 0) { \
            uiInitMenuHandle_Metropolis(prefix##index, enter, exit, update, 0, 0); \
            prefix##index##Initialized = 1; \
        } \
    } while (0)

/* uiGetPlayerPercentHudHandle_Metropolis  80 instructions
 * proposed : uiGetPlayerPercentHudHandle  == uiGetPlayerPercentHudHandle_Metropolis 0x49be18
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex indexes a four-entry stack table without a bound
 * evidence : lazily initializes handles 0x248878/98/b8/d8 with enter 0x49b5a0, exit 0x49bde8,
 *            update 0x49bb40, and null render callbacks
 */
void *uiGetPlayerPercentHudHandle_Metropolis(int playerIndex)
{
    void *handles[4];
    INIT_PLAYER_HANDLE(g_uiPlayerPercentHudHandle_Metropolis_, 0,
        (void *)0x0049b5a0, (void *)0x0049bde8, (void *)0x0049bb40);
    INIT_PLAYER_HANDLE(g_uiPlayerPercentHudHandle_Metropolis_, 1,
        (void *)0x0049b5a0, (void *)0x0049bde8, (void *)0x0049bb40);
    INIT_PLAYER_HANDLE(g_uiPlayerPercentHudHandle_Metropolis_, 2,
        (void *)0x0049b5a0, (void *)0x0049bde8, (void *)0x0049bb40);
    INIT_PLAYER_HANDLE(g_uiPlayerPercentHudHandle_Metropolis_, 3,
        (void *)0x0049b5a0, (void *)0x0049bde8, (void *)0x0049bb40);
    handles[0] = g_uiPlayerPercentHudHandle_Metropolis_0;
    handles[1] = g_uiPlayerPercentHudHandle_Metropolis_1;
    handles[2] = g_uiPlayerPercentHudHandle_Metropolis_2;
    handles[3] = g_uiPlayerPercentHudHandle_Metropolis_3;
    return handles[playerIndex];
}

/* uiGetPlayerStatusHudHandle_Metropolis  80 instructions
 * proposed : uiGetPlayerStatusHudHandle  == uiGetPlayerStatusHudHandle_Metropolis 0x49ed70
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : lazily initializes handles 0x248948/68/88/a8 with enter 0x49e030, exit 0x49ed40,
 *            update 0x49eb08, and null render callbacks
 */
void *uiGetPlayerStatusHudHandle_Metropolis(int playerIndex)
{
    void *handles[4];
    INIT_PLAYER_HANDLE(g_uiPlayerStatusHudHandle_Metropolis_, 0,
        (void *)0x0049e030, (void *)0x0049ed40, (void *)0x0049eb08);
    INIT_PLAYER_HANDLE(g_uiPlayerStatusHudHandle_Metropolis_, 1,
        (void *)0x0049e030, (void *)0x0049ed40, (void *)0x0049eb08);
    INIT_PLAYER_HANDLE(g_uiPlayerStatusHudHandle_Metropolis_, 2,
        (void *)0x0049e030, (void *)0x0049ed40, (void *)0x0049eb08);
    INIT_PLAYER_HANDLE(g_uiPlayerStatusHudHandle_Metropolis_, 3,
        (void *)0x0049e030, (void *)0x0049ed40, (void *)0x0049eb08);
    handles[0] = g_uiPlayerStatusHudHandle_Metropolis_0;
    handles[1] = g_uiPlayerStatusHudHandle_Metropolis_1;
    handles[2] = g_uiPlayerStatusHudHandle_Metropolis_2;
    handles[3] = g_uiPlayerStatusHudHandle_Metropolis_3;
    return handles[playerIndex];
}

/* uiGetRadarHudHandle_Metropolis  80 instructions
 * proposed : uiGetRadarHudHandle  == uiGetRadarHudHandle_Metropolis 0x4a2d48
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : lazily initializes handles 0x2489f8/a18/a38/a58 with enter 0x4a0cb8,
 *            exit 0x4a2d28, update 0x4a1e80, and null render callbacks
 */
void *uiGetRadarHudHandle_Metropolis(int playerIndex)
{
    void *handles[4];
    INIT_PLAYER_HANDLE(g_uiRadarHudHandle_Metropolis_, 0,
        (void *)0x004a0cb8, (void *)0x004a2d28, (void *)0x004a1e80);
    INIT_PLAYER_HANDLE(g_uiRadarHudHandle_Metropolis_, 1,
        (void *)0x004a0cb8, (void *)0x004a2d28, (void *)0x004a1e80);
    INIT_PLAYER_HANDLE(g_uiRadarHudHandle_Metropolis_, 2,
        (void *)0x004a0cb8, (void *)0x004a2d28, (void *)0x004a1e80);
    INIT_PLAYER_HANDLE(g_uiRadarHudHandle_Metropolis_, 3,
        (void *)0x004a0cb8, (void *)0x004a2d28, (void *)0x004a1e80);
    handles[0] = g_uiRadarHudHandle_Metropolis_0;
    handles[1] = g_uiRadarHudHandle_Metropolis_1;
    handles[2] = g_uiRadarHudHandle_Metropolis_2;
    handles[3] = g_uiRadarHudHandle_Metropolis_3;
    return handles[playerIndex];
}

/* uiGetPlayerRosterHudHandle_Metropolis  80 instructions
 * proposed : uiGetPlayerRosterHudHandle  == uiGetPlayerRosterHudHandle_Metropolis 0x4a4980
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : lazily initializes handles 0x248ae0/b00/b20/b40 with enter 0x4a36d0,
 *            exit 0x4a4960, update 0x4a3f68, and null render callbacks
 */
void *uiGetPlayerRosterHudHandle_Metropolis(int playerIndex)
{
    void *handles[4];
    INIT_PLAYER_HANDLE(g_uiPlayerRosterHudHandle_Metropolis_, 0,
        (void *)0x004a36d0, (void *)0x004a4960, (void *)0x004a3f68);
    INIT_PLAYER_HANDLE(g_uiPlayerRosterHudHandle_Metropolis_, 1,
        (void *)0x004a36d0, (void *)0x004a4960, (void *)0x004a3f68);
    INIT_PLAYER_HANDLE(g_uiPlayerRosterHudHandle_Metropolis_, 2,
        (void *)0x004a36d0, (void *)0x004a4960, (void *)0x004a3f68);
    INIT_PLAYER_HANDLE(g_uiPlayerRosterHudHandle_Metropolis_, 3,
        (void *)0x004a36d0, (void *)0x004a4960, (void *)0x004a3f68);
    handles[0] = g_uiPlayerRosterHudHandle_Metropolis_0;
    handles[1] = g_uiPlayerRosterHudHandle_Metropolis_1;
    handles[2] = g_uiPlayerRosterHudHandle_Metropolis_2;
    handles[3] = g_uiPlayerRosterHudHandle_Metropolis_3;
    return handles[playerIndex];
}

/* uiGetPlayerScoreStatusHudHandle_Metropolis  80 instructions
 * proposed : uiGetPlayerScoreStatusHudHandle  == uiGetPlayerScoreStatusHudHandle_Metropolis 0x4a6540
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : playerIndex is unchecked
 * evidence : lazily initializes handles 0x248b80/ba0/bc0/be0 with enter 0x4a4b40,
 *            exit 0x4a6510, update 0x4a5d08, and null render callbacks
 */
void *uiGetPlayerScoreStatusHudHandle_Metropolis(int playerIndex)
{
    void *handles[4];
    INIT_PLAYER_HANDLE(g_uiPlayerScoreHudHandle_Metropolis_, 0,
        (void *)0x004a4b40, (void *)0x004a6510, (void *)0x004a5d08);
    INIT_PLAYER_HANDLE(g_uiPlayerScoreHudHandle_Metropolis_, 1,
        (void *)0x004a4b40, (void *)0x004a6510, (void *)0x004a5d08);
    INIT_PLAYER_HANDLE(g_uiPlayerScoreHudHandle_Metropolis_, 2,
        (void *)0x004a4b40, (void *)0x004a6510, (void *)0x004a5d08);
    INIT_PLAYER_HANDLE(g_uiPlayerScoreHudHandle_Metropolis_, 3,
        (void *)0x004a4b40, (void *)0x004a6510, (void *)0x004a5d08);
    handles[0] = g_uiPlayerScoreHudHandle_Metropolis_0;
    handles[1] = g_uiPlayerScoreHudHandle_Metropolis_1;
    handles[2] = g_uiPlayerScoreHudHandle_Metropolis_2;
    handles[3] = g_uiPlayerScoreHudHandle_Metropolis_3;
    return handles[playerIndex];
}
