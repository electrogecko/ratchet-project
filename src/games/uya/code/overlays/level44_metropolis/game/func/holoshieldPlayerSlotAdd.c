/* shelf-compile-profile: opt_stack */
/* Subsystem: func | Shelf: holoshieldPlayerSlotAdd */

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