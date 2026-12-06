/* Small four/five-slot table helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_holoshieldPlayerSlots_Metropolis[][4];        /* 0x2bf000 */

/* holoshieldPlayerSlotAdd_Metropolis  16 instructions
 * contract : place moby in the first empty slot of the selected four-slot player row
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index is unchecked; a full row silently drops the moby
 *
 * ## ADDS TO THE FIRST EMPTY HOLOSHIELD SLOT WITHOUT DUPLICATE CHECKING
 */
void holoshieldPlayerSlotAdd_Metropolis(void *moby, int playerIndex)
{
    int slot;
    for (slot = 0; slot < 4; ++slot) {
        if (g_holoshieldPlayerSlots_Metropolis[playerIndex][slot] == 0) {
            g_holoshieldPlayerSlots_Metropolis[playerIndex][slot] = moby;
            return;
        }
    }
}

/* holoshieldPlayerSlotsFull_Metropolis  16 instructions
 * contract : return one iff all four slots in the selected player row are occupied
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index is unchecked
 *
 * ## STOPS AT THE FIRST EMPTY HOLOSHIELD PLAYER SLOT
 */
int holoshieldPlayerSlotsFull_Metropolis(int playerIndex)
{
    int slot;
    for (slot = 0; slot < 4; ++slot) {
        if (g_holoshieldPlayerSlots_Metropolis[playerIndex][slot] == 0)
            return 0;
    }
    return 1;
}

/* holoshieldPlayerSlotRemove_Metropolis  17 instructions
 * contract : clear the first matching slot and report success
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index is unchecked
 *
 * ## REMOVES AT MOST ONE MATCH FROM A HOLOSHIELD PLAYER ROW
 */
int holoshieldPlayerSlotRemove_Metropolis(void *moby, int playerIndex)
{
    int slot;
    for (slot = 0; slot < 4; ++slot) {
        if (g_holoshieldPlayerSlots_Metropolis[playerIndex][slot] == moby) {
            g_holoshieldPlayerSlots_Metropolis[playerIndex][slot] = 0;
            return 1;
        }
    }
    return 0;
}

/* oClass166fTrackedSlotsEmpty_Metropolis  12 instructions
 * contract : return one iff all five tracked source UIDs at pvar +0x70 are zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar pointer is trusted
 *
 * ## TESTS THE COMPLETE FIVE-UID SOURCE ARRAY
 *
 * CORRECTION (batch 533): this array was previously called the cached-moby pointer array.
 * The update passes pvar +0xA4 as the first (cached pointer) argument to
 * oClass166fRefreshTrackedMoby and pvar +0x70 as its second (source UID) argument.  This helper
 * therefore decides whether all source UIDs are absent, not whether the cached resolutions are.
 */
int oClass166fTrackedSlotsEmpty_Metropolis(const void *pvar)
{
    const int *sourceUids =
        (const int *)((const unsigned char *)pvar + 0x70);
    int slot;
    for (slot = 0; slot < 5; ++slot) {
        if (sourceUids[slot] != 0)
            return 0;
    }
    return 1;
}
