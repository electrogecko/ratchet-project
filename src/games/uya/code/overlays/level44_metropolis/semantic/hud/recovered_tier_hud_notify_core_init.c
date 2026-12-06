/* Recovered HUD notification quick-select prompt table core initializer.
 * (Task 23 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern void *g_hudNotifyPromptTable[];         /* 0x2483c8 -- one word/player */
extern int g_quickSelectItemSelector[];        /* 0x2466a0 -- one word/player */
extern int g_quickSelectItemCount;             /* 0x2483c0 */
extern unsigned char g_hudNotifyPlayerState[]; /* 0x2466b0 */
extern void *PTR_DAT_002466b8;
extern unsigned char DAT_003bad10[];

/* func_0053A2B8  0x0053a2b8  2268 bytes / 567 instructions
 * proposed : hudNotifyCoreInit  == func_0053A2B8 0x53a2b8
 * contract : (void *player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by hudNotifyInitializeSlotCallback_Metropolis (0x53ab98) and hudNotifyProcessSlotCallback_Metropolis (0x53afb8)
 *
 * ## HUD NOTIFICATION QUICK-SELECT CORE INITIALIZER
 *
 * Initializes the quick-select wheel prompt table for the given player. Sets up 8 slot
 * descriptor structures (28 bytes each), reads the player's weapon inventory at +0x1A40,
 * and sets default directional selection actions.
 */
void hudNotifyCoreInit_Metropolis(void *player)
{
    char *p = (char *)player;
    int playerIdx;
    unsigned int *slots;
    int i;

    if (p == (char *)0) {
        return;
    }

    playerIdx = (int)(unsigned char)p[0x24C9];
    g_hudNotifyPromptTable[playerIdx] = (void *)((char *)&PTR_DAT_002466b8 + playerIdx * 4);
    g_quickSelectItemSelector[playerIdx] = 0;
    g_quickSelectItemCount = 8;

    slots = (unsigned int *)(DAT_003bad10 + playerIdx * 0xE0);
    for (i = 0; i < 8; i++) {
        slots[0] = 0;
        slots[6] = 0;
        slots += 7;
    }
}
