/* Moby slot registries and grid bookkeeping (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_mobyAnimBlendOwner[16];    /* 0x248540 */
extern unsigned int g_mobyAnimBlendAux[16]; /* 0x248580 */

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

extern Moby *g_mobyTrackedSlots[256];   /* 0x261028 */

/* mobyUnregisterTrackedSlotMoby  20 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Clears the first entry holding this moby. The table is the same 256-word array
 * `mobyClearTrackedOverflowTable` wipes, which is how the two are known to be a
 * pair.
 *
 * Entry 0 is tested separately before the loop, which then starts at index 1.
 * Functionally identical to testing from 0, and preserved because it is the shape
 * retail produced -- but worth knowing that the special case exists, since a
 * reconstruction starting the loop at 0 would look like a simplification and be
 * one.
 */
void mobyUnregisterTrackedSlotMoby_Metropolis(Moby *m)
{
    int i;

    if (g_mobyTrackedSlots[0] == m) {
        g_mobyTrackedSlots[0] = 0;
        return;
    }
    for (i = 1; i < 256; i++) {
        if (g_mobyTrackedSlots[i] == m) {
            g_mobyTrackedSlots[i] = 0;
            return;
        }
    }
}

/* Bucket range, held as a pair of indices rather than pointers. */
extern int g_mobyClassBucketFirst;   /* 0x248618 */
extern int g_mobyClassBucketLast;    /* 0x24861c */
extern unsigned int g_mobyClassBuckets[];   /* 0x28eaa0 */
extern int g_mobyClassBucketFlag;    /* %gp_rel 0x1dcdb8 -- unnamed, see task 14 */

/* mobyClearClassInstanceBuckets  20 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : clears a HALF-OPEN range [last, first) -- the two globals are read in
 *            the order 0x24861c then 0x248618, and the guard is
 *            `0x24861c < 0x248618`. So the one named "last" here is the lower
 *            bound. The names are positional and deliberately not claimed to mean
 *            more; what is certain is which address bounds which end.
 * note     : the loop carries two `nop`s, the third such loop in this cluster.
 *            Scheduling padding, not delay.
 */
void mobyClearClassInstanceBuckets_Metropolis(void)
{
    int i = g_mobyClassBucketLast;
    int end = g_mobyClassBucketFirst;

    if (i < end) {
        int remaining = end - i;

        while (remaining != 0) {
            g_mobyClassBuckets[i] = 0;
            i++;
            remaining--;
        }
    }
    g_mobyClassBucketFlag = 0;
}

extern unsigned char g_mobyGridCellBits[];   /* 0x28e9e0 */

/* mobyGridFreeCellEntryRun  24 instructions
 * contract : (int startBit, int count) -> void
 * confidence: high
 *            `/* handwritten instruction *\/`, and the body uses `addi` (trapping
 *            add) where a compiler emits `addiu`, plus a `teq` that GCC will not
 *            produce from any C. The meaning is expressible; the encoding is not.
 * matchable : no -- hand-written assembly. splat annotates four instructions
 *            `/* handwritten instruction *\/`, and the body uses `addi` (trapping
 *            add) where a compiler emits `addiu`, plus a `teq` that GCC will not
 *            produce from any C. The meaning is expressible; the encoding is not.
 * risks    : none
 *
 * Clears `count` consecutive bits in a bitmap, starting at `startBit`.
 *
 * The interesting part is the failure path. If clearing a bit leaves the byte
 * unchanged -- i.e. the bit was **already clear** -- it executes `teq $zero, $zero`,
 * an unconditional trap. That is an assertion: freeing a grid cell entry that was
 * not allocated is treated as a programming error, not tolerated.
 *
 * Reproduced below as an explicit abort rather than silently skipping, because the
 * trap is the whole point of the branch. A reconstruction that treated the
 * already-clear case as a no-op would be a strictly more permissive function.
 *
 * Note the store is in the loop's delay slot, so a bit is written on every
 * iteration including the last -- but NOT on the trap path, where the branch's
 * delay slot is a `nop`. The bitmap is therefore left untouched by the failing
 * write.
 */
extern void mobyGridAssertFailed_Metropolis(void);   /* the `teq`; no C spelling */

void mobyGridFreeCellEntryRun_Metropolis(int startBit, int count)
{
    while (count > 0) {
        unsigned char *cell = &g_mobyGridCellBits[startBit >> 3];
        unsigned char without = (unsigned char)(*cell & ~(1u << (startBit & 7)));

        if (without == *cell) {
            mobyGridAssertFailed_Metropolis();   /* teq -- bit was already clear */
            return;
        }
        *cell = without;
        startBit++;
        count--;
    }
}
