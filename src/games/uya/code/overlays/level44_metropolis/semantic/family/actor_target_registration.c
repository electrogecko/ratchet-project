/* Family-two actor-target and path registration (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_family2ActiveActorTargetTable_Metropolis[];                  /* 0x33f950 */
extern int g_family2ActorTargetSearchTable_Metropolis[];                  /* 0x33fb30 */
extern void family2ActorTargetEnsureSearchTableInit_Metropolis(void);     /* 0x52f928 */
extern unsigned char *family2ObjectFindByUid_Metropolis(int uid);         /* 0x530f20 */

#define ACTIVE_TARGET_COUNT          40
#define ACTIVE_TARGET_RECORD_WORDS   3
#define ACTIVE_TARGET_UID            0
#define ACTIVE_TARGET_MODE           1
#define ACTIVE_TARGET_OBJECT         2

#define SEARCH_TARGET_COUNT          30
#define SEARCH_TARGET_RECORD_WORDS   3
#define SEARCH_CONTROL_PATH          0
#define SEARCH_TEAM_PATH             1
#define SEARCH_GROUP                 2

#define FAMILY2_OBJECT_MOBY          0x1C
#define MOBY_TARGET_FLAGS            0xBE

/* family2ObjectRegisterActiveActorTarget  304 bytes / 76 instructions
 * contract : (uid,mode) -> one on registration, minus one on full table/missing object
 * confidence: high -- free scan, eager pointer store, lookup gate, all flag masks, and field stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : missing lookup leaves companion metadata stale; successful lookup assumes a nonnull moby
 *
 * ## MODE SELECTS MUTUALLY EXCLUSIVE MOBY FLAG BITS
 *
 * Mode zero sets bit 0x10 and clears 0x08; mode one sets 0x08 and clears 0x10; every other value
 * clears both. The object pointer is stored into free record word two before lookup failure is
 * tested. A failed lookup leaves UID zero and mode unchanged, so the record remains reusable but
 * can retain stale mode metadata. A found family record's moby pointer is dereferenced unchecked.
 */
int family2ObjectRegisterActiveActorTarget_Metropolis(int uid, int targetMode)
{
    int index;
    int *entry;
    unsigned char *object;
    unsigned char *moby;

    for (index = 0; index < ACTIVE_TARGET_COUNT; ++index) {
        if (g_family2ActiveActorTargetTable_Metropolis[
                index * ACTIVE_TARGET_RECORD_WORDS + ACTIVE_TARGET_UID] == 0)
            break;
    }
    if (index == ACTIVE_TARGET_COUNT)
        return -1;

    entry = g_family2ActiveActorTargetTable_Metropolis +
            index * ACTIVE_TARGET_RECORD_WORDS;
    object = family2ObjectFindByUid_Metropolis(uid);
    entry[ACTIVE_TARGET_OBJECT] = (int)object;
    if (object == 0)
        return -1;

    moby = *(unsigned char **)(object + FAMILY2_OBJECT_MOBY);
    if (targetMode == 0) {
        moby[MOBY_TARGET_FLAGS] |= 0x10;
        moby[MOBY_TARGET_FLAGS] &= (unsigned char)~0x08;
    } else if (targetMode == 1) {
        moby[MOBY_TARGET_FLAGS] |= 0x08;
        moby[MOBY_TARGET_FLAGS] &= (unsigned char)~0x10;
    } else {
        moby[MOBY_TARGET_FLAGS] &= (unsigned char)~0x08;
        moby[MOBY_TARGET_FLAGS] &= (unsigned char)~0x10;
    }

    entry[ACTIVE_TARGET_MODE] = targetMode;
    entry[ACTIVE_TARGET_UID] = uid;
    return 1;
}

/* family2ActorTargetAddControlPathEntry  216 bytes / 54 instructions
 * contract : (pathListIndex,group) -> void; adds the first control entry for a unique group
 * confidence: high -- initialization, duplicate key, both-empty test, 30-entry bound, and stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a team-only entry with the same group blocks control registration
 *
 * Control registration treats word two (group) as its global duplicate key, regardless of which
 * lane is populated. It allocates only a record whose control and team path words are both minus
 * one, then stores the path in word zero and group in word two. Partially occupied records are never
 * completed, and a full table is silently ignored.
 */
void family2ActorTargetAddControlPathEntry_Metropolis(int pathListIndex, int group)
{
    int i;
    family2ActorTargetEnsureSearchTableInit_Metropolis();
    for (i = 0; i < SEARCH_TARGET_COUNT; ++i) {
        int *entry = g_family2ActorTargetSearchTable_Metropolis +
                     i * SEARCH_TARGET_RECORD_WORDS;
        if (entry[SEARCH_GROUP] == group)
            return;
        if (entry[SEARCH_CONTROL_PATH] == -1 && entry[SEARCH_TEAM_PATH] == -1) {
            entry[SEARCH_CONTROL_PATH] = pathListIndex;
            entry[SEARCH_GROUP] = group;
            return;
        }
    }
}

/* family2ActorTargetAddTeamPathEntry  200 bytes / 50 instructions
 * contract : (pathListIndex,group) -> void; adds a unique team-path index to a fully empty record
 * confidence: high -- initialization, lane-one duplicate test, both-empty rule, bounds, and stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : group is not part of duplicate identity; partially occupied records remain unusable
 *
 * The team twin deduplicates only word one (path-list index), not group. It likewise requires both
 * path lanes to be minus one, writes word one and group, and silently drops the request at capacity.
 */
void family2ActorTargetAddTeamPathEntry_Metropolis(int pathListIndex, int group)
{
    int i;
    family2ActorTargetEnsureSearchTableInit_Metropolis();
    for (i = 0; i < SEARCH_TARGET_COUNT; ++i) {
        int *entry = g_family2ActorTargetSearchTable_Metropolis +
                     i * SEARCH_TARGET_RECORD_WORDS;
        if (entry[SEARCH_TEAM_PATH] == pathListIndex)
            return;
        if (entry[SEARCH_CONTROL_PATH] == -1 && entry[SEARCH_TEAM_PATH] == -1) {
            entry[SEARCH_TEAM_PATH] = pathListIndex;
            entry[SEARCH_GROUP] = group;
            return;
        }
    }
}
