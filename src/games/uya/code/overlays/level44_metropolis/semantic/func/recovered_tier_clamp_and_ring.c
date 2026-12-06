/* Recovered direct-call clamped approach and ring-buffer sampling (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

#define PL_RING_WRITE  0x2340
#define PL_RING_COUNT  0x2344
#define PL_RING_BASE   0x1FC0   /* 32 floats */
#define RING_MASK      31

/* metropolisRecoveredDirectCall_00477d88  80 bytes / 20 instructions
 * proposed : approachClampedReturningRemainder  == metropolisRecoveredDirectCall_00477d88 0x477d88
 * evidence : sole caller `weaponPickupPlayHitFeedback`; it moves a stored value toward a target by
 *            at most a step and hands back how far is left.
 * contract : (int *current, int target, int maxStep) -> float
 * confidence: medium-high
 * matchable: NO -- hand-written assembly (trapping `neg`)
 * risks    : none
 *
 * ## TRAPPING `neg` ALONGSIDE UNSIGNED `negu` IN ONE FUNCTION
 *
 *     negu $3,$6        ; 0x477d98 -- the non-trapping form
 *     ...
 *     neg  $3,$3        ; 0x477dc0 -- the TRAPPING form (sub $3,$0,$3)
 *
 * GCC 3.2.3 emits `negu`/`subu` throughout; it does not mix the two. The trapping `neg` is the
 * same tell as the trapping `add`/`addi` in batch 8, and its presence next to a `negu` is what
 * makes it decisive rather than incidental. Tagged `matchable: NO`.
 *
 * Running total: **7 of 47 reconstructions are hand-written.**
 *
 * ## THE CLAMP IS ASYMMETRIC IN SHAPE THOUGH NOT IN VALUE
 *
 *     delta = target - *current;
 *     if (maxStep < delta)      delta = maxStep;       /- branch -/
 *     else if (delta < -maxStep) delta = -maxStep;     /- movn, no branch -/
 *
 * The upper clamp is a branch; the lower is a conditional move (`movn`). Same arithmetic, two
 * different code shapes, so a symmetric `if/else if` reconstruction will not lay out the same
 * way. `-maxStep` is computed in the *first* branch's delay slot and therefore exists on both
 * paths.
 *
 * ## THE RETURN IS AN ABSOLUTE VALUE, VIA A BRANCH-LIKELY NEGATE
 *
 *     blezl $3,0x477dc4
 *       neg $3,$3          ; only when the remainder is <= 0
 *     mtc1 $3,$f0
 *     cvt.s.w $f0,$f0
 *
 * So the result is `|target - *current|` **after** the step, converted to float. A caller reading
 * it as a signed remainder loses the direction entirely -- it is a distance, not an error term.
 *
 * Note `*current` is re-loaded after the clamp (`lw $2,0($4)` at `0x477dac`) rather than reusing
 * the value from entry, even though nothing can have changed it.
 */
float approachClampedReturningRemainder_Metropolis(int *current, int target, int maxStep)
{
    int delta = target - *current;
    int remainder;

    if (maxStep < delta) {
        delta = maxStep;
    } else if (delta < -maxStep) {
        delta = -maxStep;
    }

    *current = *current + delta;
    remainder = target - *current;
    if (remainder <= 0) {
        remainder = -remainder;
    }
    return (float)remainder;
}

/* metropolisRecoveredDirectCall_004f5668  80 bytes / 20 instructions
 * proposed : ringSampleBackFromWrite  == metropolisRecoveredDirectCall_004f5668 0x4f5668
 * contract : (unsigned char *player, int back) -> float
 * confidence: medium -- **no call site pins this**
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this is one of the four tier entries with **no resolvable `jal`**. Per the brief's
 *            rule 5 it is reached through a pointer or a jump table, and that table has not been
 *            found. Argument meaning is inferred entirely from the body; treat the signature as
 *            provisional and confirm it when the table turns up.
 *
 * ## A 32-ENTRY FLOAT RING INDEXED BACKWARDS FROM THE WRITE CURSOR
 *
 *     n = (back < 32) ? back : 31;          /- movn -/
 *     n = (count < n) ? count : n;          /- movn: also clamp to what exists -/
 *     i = (write - n + 31) % 32;            /- signed modulo, power-of-two idiom -/
 *     return *(float *)(player + 0x1fc0 + i * 4);
 *
 * Two clamps, both `movn`, no branches: first to the ring size, then to the number of samples
 * actually written. So asking for more history than exists returns the oldest sample rather than
 * reading uninitialised memory -- a deliberate saturation, not an accident.
 *
 * ## THE MODULO IS THE SIGNED POWER-OF-TWO IDIOM, AND THE `+31` IS BAKED IN
 *
 *     v  = write - n;
 *     t  = (v + 31 >= 0) ? (v + 31) : (v + 62);
 *     i  = (v + 31) - ((t >> 5) << 5);
 *
 * `sra` then `sll` then subtract is GCC's signed `% 32`. Both bias constants (`+31` and `+62`) are
 * materialised before the conditional move, so both are computed on every call. **Writing
 * `& 31` instead is correct only for non-negative operands and emits one instruction** -- the
 * signed form is four, and the difference is visible in any byte comparison.
 *
 * The `+31` offset inside the modulo means the sampled slot is not simply `write - n`; it is
 * `(write - n + 31) mod 32`, i.e. one *behind* in ring order. Whether that is intentional or a
 * fencepost is not decidable without the caller.
 */
float ringSampleBackFromWrite_Metropolis(unsigned char *player, int back)
{
    int count = *(int *)(player + PL_RING_COUNT);
    int write = *(int *)(player + PL_RING_WRITE);
    int n = (back < 32) ? back : RING_MASK;
    int v;
    int biased;
    int index;

    if (count < n) {
        n = count;
    }
    v = write - n;
    biased = v + 31;
    index = biased - (((biased >= 0 ? biased : v + 62) >> 5) << 5);

    return *(float *)(player + PL_RING_BASE + index * 4);
}
