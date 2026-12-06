/* Projectile-owner slot claim with recent-slot cooldown
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_projectileSlotOwners[];             /* 0x386820, rows stride 0x60 */
extern int g_projectileSlotOwnerRow_Metropolis;  /* 0x1a5e58 */
extern int g_recentHandleSlots[];                 /* 0x2472b8, pair stride 8 */
extern int g_recentHandleTimestamps[];            /* 0x2472bc, pair stride 8 */
extern int g_family2CurrentTick_Metropolis;       /* 0x1a5f78 */

/* func_003F7930  76 instructions
 * contract : no arguments -> free projectile slot index or -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner-row index is unchecked; signed tick subtraction wraps; a full cooldown ledger is bypassed
 *
 * ## CLAIMS THE FIRST FREE OWNER SLOT NOT BLOCKED BY A FRESH RECENT-SLOT RECORD
 *
 * The selected 24-word owner row is scanned from zero. Matching recent records
 * at least 2000 ticks old are freed while scanning; any newer match blocks that
 * candidate. An accepted slot is entered into the first free one of eight recent
 * records. If all eight records are occupied, retail still returns the slot but
 * cannot record its cooldown. No free owner slot returns -1.
 */
int func_003F7930(void)
{
    int *ownerRow = g_projectileSlotOwners
        + g_projectileSlotOwnerRow_Metropolis * 24;
    int slot;

    for (slot = 0; slot < 24; ++slot) {
        int recent;
        int blocked = 0;

        if (ownerRow[slot] != 0)
            continue;

        for (recent = 0; recent < 8; ++recent) {
            if (g_recentHandleSlots[recent * 2] == slot) {
                if (g_recentHandleTimestamps[recent * 2] >
                    g_family2CurrentTick_Metropolis - 2000) {
                    blocked = 1;
                    break;
                }
                g_recentHandleSlots[recent * 2] = -1;
            }
        }
        if (blocked)
            continue;

        for (recent = 0; recent < 8; ++recent) {
            if (g_recentHandleSlots[recent * 2] == -1) {
                g_recentHandleSlots[recent * 2] = slot;
                g_recentHandleTimestamps[recent * 2] =
                    g_family2CurrentTick_Metropolis;
                break;
            }
        }
        return slot;
    }

    return -1;
}
