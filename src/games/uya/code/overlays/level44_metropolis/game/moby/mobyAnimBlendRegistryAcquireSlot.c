/* shelf-compile-profile: opt_stack */
/* Subsystem: moby | Shelf: mobyAnimBlendRegistryAcquireSlot */

#include "uya_overlay_types.h"
extern void *g_mobyAnimBlendOwner[16];    /* 0x248540 */
extern unsigned int g_mobyAnimBlendAux[16]; /* 0x248580 */
extern Moby *g_mobyTrackedSlots[256];   /* 0x261028 */
extern int g_mobyClassBucketFirst;   /* 0x248618 */
extern int g_mobyClassBucketLast;    /* 0x24861c */
extern unsigned int g_mobyClassBuckets[];   /* 0x28eaa0 */
extern int g_mobyClassBucketFlag;    /* %gp_rel 0x1dcdb8 -- unnamed, see task 14 */
extern unsigned char g_mobyGridCellBits[];   /* 0x28e9e0 */
extern void mobyGridAssertFailed_Metropolis(void);   /* the `teq`; no C spelling */

/* mobyAnimBlendRegistryAcquireSlot  21 instructions
 * contract : (void *owner) -> int, the slot index, or -1 when all 16 are taken by
 *            other owners
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The acquire half of the registry `mobyAnimBlendRegistryClear` zeroes. Claims the
 * first slot that is either empty **or already this owner**, so it is idempotent --
 * calling twice for the same owner returns the same index rather than consuming a
 * second slot.
 *
 * Both cases store the owner and clear the parallel entry in the second table, and
 * retail reaches them by two different branch-likely paths that converge. Written
 * as one path here since the effect is identical; the duplication is scheduling.
 */
int mobyAnimBlendRegistryAcquireSlot_Metropolis(void *owner)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (g_mobyAnimBlendOwner[i] == 0 || g_mobyAnimBlendOwner[i] == owner) {
            g_mobyAnimBlendOwner[i] = owner;
            g_mobyAnimBlendAux[i] = 0;
            return i;
        }
    }
    return -1;
}

