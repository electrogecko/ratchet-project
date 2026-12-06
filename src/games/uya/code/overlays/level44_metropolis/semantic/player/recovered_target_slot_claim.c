/* Recovered direct-call target-slot claim (Task 16, unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

#define TS_TIMER_A   0x0140   /* short */
#define TS_TIMER_B   0x0142   /* short */
#define TS_TARGET    0x0144
#define TS_SCRATCH   0x0148
#define TS_CLAIMED   0x014C

/* metropolisRecoveredDirectCall_0047c6c8  40 bytes / 10 instructions
 * proposed : targetSlotClaimIfFree  == metropolisRecoveredDirectCall_0047c6c8 0x47c6c8
 * evidence : four call sites, all passing a target pointer in `$4` and a slot in `$5`; the body
 *            refuses when `+0x14c` is already set, otherwise stores the target and marks the slot
 *            taken. `playerTryActivateOClass18abTargetMoby` is the reconstructed caller.
 * contract : (void *target, unsigned char *slot) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two shorts at `+0x140`/`+0x142` and the word at `+0x148` are zeroed on claim and
 *            never read here, so calling them timers is inference from the reset-on-claim pattern
 *
 * ## FIRST CLAIM WINS, AND THE CALLER CANNOT TELL
 *
 *     if (slot->claimed != 0) return;      -- silently
 *     slot->target  = target;
 *     slot->claimed = 1;
 *     slot->timerA  = 0;   (short)
 *     slot->timerB  = 0;   (short)
 *     slot->scratch = 0;
 *
 * There is no return value -- `$2` holds the constant 1 on exit but that is the flag value, not a
 * result (see below). So a second claimant is refused with no signal whatsoever. Every call site
 * must therefore already know the slot is free, or not care; three of the four sites reach the
 * call through a float comparison that presumably establishes exactly that.
 *
 * ## THE FLAG CONSTANT IS BUILT IN THE REFUSAL BRANCH'S DELAY SLOT
 *
 *     lw    $2,332($5)
 *     bnez  $2,0x47c6e8       ; already claimed -> return
 *       addiu $2,$0,1         ; delay slot: the value that will be stored on the OTHER path
 *
 * `$2` is loaded with the claim flag, tested, and then immediately reused to hold the literal 1 --
 * on both paths. On the refusal path that 1 is dead and leaks into `$2` at the `jr`. **Do not
 * read it as a return value**; this function is `void` and the register is incidental. This is the
 * same trap as `effect109dDetachQueuedChild` (Task 13, batch 114), where a discarded call result
 * left a plausible-looking value in `$2` and Ghidra typed the function `void *`.
 *
 * ## FOUR CALL SITES, NOT ONE -- AND THAT MATTERS FOR THE TASK 16 SELECTOR
 *
 * The Task 16 backlog counts *distinct calling functions*, and by that measure this had one. It
 * actually has **four `jal` sites**: one in `playerTryActivateOClass18abTargetMoby` and three
 * inside a single large routine around `0x516500`-`0x516ea0`. The three share a shape --
 * `lw $4,9508($17)` (the `+0x2524` owner field seen throughout the camera and effect clusters),
 * `$5 = $30`, and `mtc1 $0,$f20` in the delay slot -- so the same slot is claimed for three
 * different targets on three mutually exclusive branches.
 *
 * That distinction is corrected in the brief: "single caller" in the backlog means one containing
 * function, not one call site. Read every site before fixing a contract.
 *
 * ## The three zeroed fields are a reset, not initialisation
 *
 * They are written *after* the claim flag, and only on the claiming path. Whatever consumes
 * `+0x140`/`+0x142`/`+0x148` therefore sees them fresh for each new target rather than carrying
 * over from the previous claimant.
 */
void targetSlotClaimIfFree_Metropolis(void *target, unsigned char *slot)
{
    if (*(int *)(slot + TS_CLAIMED) != 0) {
        return;
    }
    *(void **)(slot + TS_TARGET) = target;
    *(int *)(slot + TS_CLAIMED) = 1;
    *(short *)(slot + TS_TIMER_A) = 0;
    *(short *)(slot + TS_TIMER_B) = 0;
    *(int *)(slot + TS_SCRATCH) = 0;
}
