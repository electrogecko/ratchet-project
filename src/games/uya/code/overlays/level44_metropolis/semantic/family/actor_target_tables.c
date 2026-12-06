/* Family-two actor-target table maintenance (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_family2ActiveActorTargetTable_Metropolis[];          /* 0x33f950 */
extern int g_family2ActorTargetSearchInitialized_Metropolis;                /* 0x2463c8 */
extern int g_family2ActorTargetSearchTable_Metropolis[];                    /* 0x33fb30 */

#define ACTIVE_TARGET_COUNT 40
#define TARGET_RECORD_WORDS 3
#define SEARCH_TARGET_COUNT 30

/* family2ObjectUnregisterActiveActorTarget  56 bytes / 14 instructions
 * contract : (uid) -> one after clearing first match, minus one when absent
 * confidence: high -- table bounds, 0x0c stride, first-match exit, single-word clear, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two companion words deliberately remain stale after unregister
 *
 * ## UNREGISTER CLEARS ONLY THE UID WORD
 *
 * Retail scans 40 three-word records and zeros word zero on the first UID match. Words one and two
 * are not cleared, so an inactive record retains its former target metadata.
 */
int family2ObjectUnregisterActiveActorTarget_Metropolis(int uid)
{
    int i;
    for (i = 0; i < ACTIVE_TARGET_COUNT; ++i) {
        int *record = (int *)(g_family2ActiveActorTargetTable_Metropolis + i * 0x0C);
        if (record[0] == uid) {
            record[0] = 0;
            return 1;
        }
    }
    return -1;
}

/* family2ActorTargetEnsureSearchTableInit  72 bytes / 18 instructions
 * contract : () -> void; initializes 30 three-word records once
 * confidence: high -- guard, base/end, all three stores, stride, count, and final flag are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : initialization flag is ordinary global state and has no synchronization
 *
 * A zero flag fills every word of the 30-record search table with minus one, then stores flag one.
 * Later calls perform no table access. Concurrent first calls could race and are not serialized.
 */
void family2ActorTargetEnsureSearchTableInit_Metropolis(void)
{
    int i;
    if (g_family2ActorTargetSearchInitialized_Metropolis != 0)
        return;
    for (i = 0; i < SEARCH_TARGET_COUNT; ++i) {
        g_family2ActorTargetSearchTable_Metropolis[i * TARGET_RECORD_WORDS + 0] = -1;
        g_family2ActorTargetSearchTable_Metropolis[i * TARGET_RECORD_WORDS + 1] = -1;
        g_family2ActorTargetSearchTable_Metropolis[i * TARGET_RECORD_WORDS + 2] = -1;
    }
    g_family2ActorTargetSearchInitialized_Metropolis = 1;
}
