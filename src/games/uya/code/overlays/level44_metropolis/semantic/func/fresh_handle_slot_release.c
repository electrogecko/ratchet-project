/* Unnamed recent-handle slot release helper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_recentHandleSlots[];             /* 0x2472b8, pair stride 8 */
extern int g_recentHandleTimestamps[];        /* 0x2472bc, pair stride 8 */
extern int g_family2CurrentTick_Metropolis;   /* 0x1a5f78 */

/* func_003F7A68  25 instructions
 * contract : (handle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : tick subtraction is nontrapping 32-bit arithmetic across wraparound
 *
 * ## ONLY A MATCH NEWER THAN CURRENT-TICK MINUS 2000 IS RELEASED
 *
 * The helper probes exactly eight interleaved handle/timestamp pairs. A stale
 * matching handle does not stop the scan, so a later fresh duplicate can still
 * be cleared. The successful -1 store occupies the return delay slot.
 */
void func_003F7A68(int handle)
{
    int i;

    for (i = 0; i < 8; ++i) {
        if (g_recentHandleSlots[i * 2] == handle &&
            g_recentHandleTimestamps[i * 2] >
                g_family2CurrentTick_Metropolis - 2000) {
            g_recentHandleSlots[i * 2] = -1;
            return;
        }
    }
}
