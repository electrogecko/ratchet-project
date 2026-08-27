/* Recovered direct-call DMA wait loops, timer wrappers and stamp updates (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern int vaFastDecTimeInt_Metropolis(int *timer);   /* 0x451b78 */

extern int g_shieldEffectTimer;   /* 0x249204 -- ticked here, cleared by 0x4c3d00 (batch 5) */

#define PL_STAMP        0x0568
#define PL_CACHE_A      0x034C
#define PL_CACHE_B      0x0350

#define DMA_STATUS_BUSY 0x0100
#define DMA_REG_OFFSET  (-12288)   /* -0x3000 from the base the caller supplies */

/* metropolisRecoveredDirectCall_004bba5c  40 bytes / 10 instructions
 * metropolisRecoveredDirectCall_004bce30  40 bytes / 10 instructions
 * proposed : gfxWaitDmaChannelIdleA  == metropolisRecoveredDirectCall_004bba5c 0x4bba5c
 *            gfxWaitDmaChannelIdleB  == metropolisRecoveredDirectCall_004bce30 0x4bce30
 * contract : (unsigned char *registerBase) -> void
 * confidence: medium-high
 * matchable: NO -- hand-written assembly
 * risks    : which hardware register `base - 0x3000` lands on is not recoverable here; the
 *            caller supplies the base and no call site loads it from a named symbol
 *
 * ## HAND-WRITTEN: `$at` IS THE LOOP VARIABLE AND `$31` IS CLOBBERED IN THE `jr` DELAY SLOT
 *
 *     loop:
 *       lw   $1,-12288($4)        <- $at, the assembler's reserved temporary
 *       nop
 *       nop
 *       nop
 *       andi $1,$1,0x100
 *       nop
 *       bnez $1,loop
 *       nop
 *     jr $31
 *       lui $31,0x7000            <- return address overwritten AFTER the jump is latched
 *
 * Two independent tells, either of which is decisive:
 *
 * 1. **`$1`/`$at` used as a general register.** No compiler emits this; it requires `.set noat`.
 * 2. **`lui $31,0x7000` in the `jr` delay slot.** The branch target is already latched, so the
 *    jump still returns correctly -- but `$31` is left holding `0x70000000`, the EE scratchpad
 *    base. That is a free instruction slot being used to hand the caller a constant through the
 *    return-address register, which violates the ABI in a way no compiler would produce.
 *
 * Both are catalogued in the Task 13 handoff section 8.3. **Reconstructable, not matchable.**
 * The C below states the behaviour; it cannot produce these bytes.
 *
 * ## THE `nop`s ARE REAL AND OBJDUMP HIDES THEM
 *
 * The listing shows 7 instructions for a 40-byte body. The three missing words at
 * `0x4bba60`-`0x4bba68` are a bare `...` line -- objdump collapsing zero bytes. They are `nop`s
 * separating the load from its use.
 *
 * That spacing is the point: this is a hardware-register poll, and the delay is deliberate. A
 * reconstruction that emits a tight `while` loop has changed the timing behaviour even if the
 * logic matches. **Second sighting of the `...` trap** (see `0x439670`, batch 2) -- always check
 * the instruction count against `size / 4`.
 *
 * ## An exact twin pair
 *
 * The two are byte-for-byte identical, 5,588 bytes apart, and neither is a tail call to the other.
 * `0x4bba5c` is called from `gfxBuildTerrainRenderBuckets`; `0x4bce30` has **no resolvable `jal`
 * at all** -- one of the four such entries in the tier, so it is reached through a pointer or a
 * jump table. Do not collapse them.
 */
void gfxWaitDmaChannelIdleA_Metropolis(volatile unsigned char *registerBase)
{
    while (*(volatile int *)(registerBase + DMA_REG_OFFSET) & DMA_STATUS_BUSY) {
    }
}

void gfxWaitDmaChannelIdleB_Metropolis(volatile unsigned char *registerBase)
{
    while (*(volatile int *)(registerBase + DMA_REG_OFFSET) & DMA_STATUS_BUSY) {
    }
}

/* metropolisRecoveredDirectCall_004c3c00  36 bytes / 9 instructions
 * proposed : shieldEffectTickTimer  == metropolisRecoveredDirectCall_004c3c00 0x4c3c00
 * evidence : it calls `vaFastDecTimeInt` on `0x249204` -- the exact word that
 *            `shieldEffectClearSlots` (`0x4c3d00`, batch 5) clears gp-relative. Sole caller
 *            `shieldEffectUpdate` calls both.
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT RETRO-FITS BATCH 5: `0x249204` IS A TIMER, NOT A "SLOT"
 *
 * Batch 5 named `0x249200`/`0x249204` `g_shieldEffectSlotA`/`SlotB` because all that was visible
 * was a pair of adjacent words being zeroed. This function ticks `0x249204` through
 * `vaFastDecTimeInt`, so it is a **countdown timer** and the clear is a reset.
 *
 * That is the neighbour-sweep rule from batch 6 paying off a second time: `0x4c3c00` and
 * `0x4c3d00` are 256 bytes apart, both called from `shieldEffectUpdate`, and reading them
 * together names the field that neither names alone. The batch-5 file should be renamed when
 * next touched.
 *
 * ## The return value is discarded, and GCC did not tail-call
 *
 * `vaFastDecTimeInt` returns whether the timer expired (Task 13, the `vaFastDecTime*` family
 * counts **down** with zero terminal). Nothing here reads `$2`. As with every thin wrapper in
 * this overlay, a full 16-byte frame is built and `$31` saved and restored around a call that
 * could have been a `j`.
 *
 * The address is built with `lui`+`addiu` into `$4` *before* `$31` is saved, and the `jal` delay
 * slot is a bare `nop` -- there was nothing left to marshal.
 */
void shieldEffectTickTimer_Metropolis(void)
{
    vaFastDecTimeInt_Metropolis(&g_shieldEffectTimer);
}

/* metropolisRecoveredDirectCall_00487c48  36 bytes / 9 instructions
 * proposed : playerAdvanceStampInvalidatingCaches  == metropolisRecoveredDirectCall_00487c48 0x487c48
 * evidence : sole caller `playerCreateLocalForSlot`; it stores a monotonically-compared value and
 *            zeroes two fields only when the value advanced.
 * contract : (unsigned char *player, int stamp) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x568`, `+0x34c` and `+0x350` are unnamed elsewhere; "stamp" and "caches" are the
 *            shape, not evidence of meaning
 *
 * ## THE STORE IS UNCONDITIONAL, THE CLEARS ARE NOT
 *
 *     lw   $2,1384($4)          ; old
 *     subu $2,$5,$2             ; new - old
 *     blez $2,0x487c64          ; not an advance -> return
 *       sw $5,1384($4)          ; delay slot: the new value lands EITHER WAY
 *     sw $0,848($4)             ; +0x350 = 0
 *     jr $31
 *       sw $0,844($4)           ; +0x34c = 0
 *
 * The delay slot means a *regression* still overwrites the stored value -- it just does not
 * invalidate the two dependent fields. So the field is not a monotonic counter; it tracks the
 * last value written, and only forward motion clears the caches.
 *
 * The comparison is `subu` then `blez` on the difference, **not** `slt`. That makes it a signed
 * test on a wrapped difference, so it behaves correctly across a 32-bit wrap in a way a direct
 * `new > old` comparison would not. Worth preserving: the idiom is deliberate.
 *
 * ## Two `jr` exits, and the second is bare
 *
 * The early-out at `0x487c64` is its own `jr $31` with a `nop` delay slot rather than a branch to
 * a shared epilogue. Nine instructions, no frame, leaf.
 */
void playerAdvanceStampInvalidatingCaches_Metropolis(unsigned char *player, int stamp)
{
    int previous = *(int *)(player + PL_STAMP);

    *(int *)(player + PL_STAMP) = stamp;
    if (stamp - previous <= 0) {
        return;
    }
    *(int *)(player + PL_CACHE_B) = 0;
    *(int *)(player + PL_CACHE_A) = 0;
}
