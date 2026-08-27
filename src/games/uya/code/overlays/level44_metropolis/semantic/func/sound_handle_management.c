/* Sound-handle ownership, stop, and allocation helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_soundHandleRecords_Metropolis[];      /* 0x1fe1a0 */

static unsigned char *soundManagementRecord(int handle)
{
    return g_soundHandleRecords_Metropolis + handle * 0x80;
}

/* soundHandleOwnedByOwner_Metropolis  20 instructions
 * contract : test owner and active state 1, 2, or 7 for a nonnegative handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail has no upper-bound check and trusts every nonnegative handle
 *
 * ## VALIDATES ONE OWNER/HANDLE PAIR AGAINST THE THREE ACTIVE STATES
 */
int soundHandleOwnedByOwner_Metropolis(const void *owner, int handle)
{
    unsigned char *record;
    unsigned int state;

    if (handle < 0)
        return 0;
    record = soundManagementRecord(handle);
    if (*(void **)(record + 0xDC) != owner)
        return 0;
    state = record[0xD0];
    return state == 1u || state == 2u || state == 7u;
}

/* soundStopHandle_Metropolis  21 instructions
 * contract : immediately clear state seven, otherwise request state four when stoppable
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : states zero and six ignore stop requests; valid range is exactly 0..51
 *
 * ## STOPS ONE HANDLE IMMEDIATELY OR TRANSITIONS IT TO THE STOPPING STATE
 */
void soundStopHandle_Metropolis(int handle)
{
    unsigned char *record;
    unsigned int state;

    if ((unsigned int)handle >= 52u)
        return;
    record = soundManagementRecord(handle);
    state = record[0xD0];
    if (state == 7u) {
        record[0xD0] = 0;
        *(void **)(record + 0xDC) = 0;
        *(void **)(record + 0x100) = 0;
    } else if (state != 0u && state != 6u) {
        record[0xD0] = 4;
    }
}

/* soundFindFreeHandleSlot_Metropolis  22 instructions
 * contract : return first state-zero slot from 42 normal or 52 reserved-enabled handles
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## FINDS THE FIRST FREE HANDLE WITH AN OPTIONAL TEN-SLOT RESERVED TAIL
 */
int soundFindFreeHandleSlot_Metropolis(int allowReservedSlots)
{
    int limit = allowReservedSlots != 0 ? 52 : 42;
    int handle;

    for (handle = 0; handle < limit; ++handle) {
        if (soundManagementRecord(handle)[0xD0] == 0)
            return handle;
    }
    return -1;
}

/* soundStopHandlesForOwner_Metropolis  36 instructions
 * contract : stop matching owner handles, optionally requiring record flag four
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner +0x6d is overwritten with 0xff after every non-null scan
 *
 * ## STOPS ALL MATCHING HANDLES THEN INVALIDATES THE OWNER'S HANDLE BYTE
 */
void soundStopHandlesForOwner_Metropolis(
    unsigned char *owner, int onlyFlagged)
{
    int handle;

    if (owner == 0)
        return;
    for (handle = 0; handle < 52; ++handle) {
        unsigned char *record = soundManagementRecord(handle);
        if (*(unsigned char **)(record + 0xDC) == owner &&
            (onlyFlagged == 0 ||
             (*(unsigned int *)(record + 0x118) & 4u) != 0))
            soundStopHandle_Metropolis(handle);
    }
    owner[0x6D] = 0xFFu;
}
