/* Ammo/health pad linked-control availability queries
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;             /* 0x2485dc */
extern int oClass0cbeLinkedPadCanUse_Metropolis(void *moby);

/* ammoPadLinkedControlCanUse_Metropolis  16 instructions
 * contract : return false for a negative link, otherwise query that moby
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the nonnegative pvar index has no upper-bound check
 *
 * ## AMMO AND HEALTH PADS USE BYTE-IDENTICAL LINK RESOLUTION
 */
int ammoPadLinkedControlCanUse_Metropolis(Moby *moby)
{
    int linkedIndex = *(int *)((unsigned char *)moby->pVar + 0x50);

    if (linkedIndex < 0)
        return 0;
    return oClass0cbeLinkedPadCanUse_Metropolis(
        vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100);
}

/* healthPadLinkedControlCanUse_Metropolis  16 instructions
 * contract : return false for a negative link, otherwise query that moby
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the nonnegative pvar index has no upper-bound check
 *
 * ## THIS IS A SEPARATE RETAIL COPY, NOT A TAIL CALL TO THE AMMO HELPER
 */
int healthPadLinkedControlCanUse_Metropolis(Moby *moby)
{
    int linkedIndex = *(int *)((unsigned char *)moby->pVar + 0x50);

    if (linkedIndex < 0)
        return 0;
    return oClass0cbeLinkedPadCanUse_Metropolis(
        vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100);
}
