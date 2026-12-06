/* Recovered direct-call stubs, predicates and small initialisers (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern int   g_shieldEffectSlotA[]; /* 0x249200, wider record; addressed absolutely */
extern int   g_shieldEffectSlotB;   /* 0x249204, runtime $gp + 0x10c4 */

#define MOBY_OCLASS   0x00AA   /* halfword */
#define MOBY_FLAG_BE  0x00BE   /* byte */

/* metropolisRecoveredDirectCall_0040dc48   8 bytes / 2 instructions
 * metropolisRecoveredDirectCall_00423a90   8 bytes / 2 instructions
 * metropolisRecoveredDirectCall_004c4048   8 bytes / 2 instructions
 * proposed : oClass18abUpdateSlotNoOp        == metropolisRecoveredDirectCall_0040dc48 0x40dc48
 *            oClass1b3aImpactSlotNoOp        == metropolisRecoveredDirectCall_00423a90 0x423a90
 *            vaPartType6eColorJitterSlotNoOp == metropolisRecoveredDirectCall_004c4048 0x4c4048
 * evidence : the name of the sole caller in each case; the bodies are empty, so there is no
 *            behaviour to name. Slot names, not behaviour names.
 * contract : (void) -> void
 * confidence: medium -- emptiness certain, naming positional
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THREE MORE `jr $31; nop` BODIES, AND NONE OF THEM TAKES AN ARGUMENT
 *
 * Unlike the two level hooks in batch 1 -- where `levelLoadInstallRuntimePackage` computed a
 * relocated pointer and a length for a function that discards both -- these three call sites
 * marshal **nothing**. There is no surviving evidence of a removed body here, only a slot that
 * had to exist.
 *
 * That brings the empty-function count in this overlay to at least thirteen. They remain three
 * distinct symbols at three addresses: the oclass function-map tables hold each address, so a
 * byte-exact build must emit all three.
 */
void oClass18abUpdateSlotNoOp_Metropolis(void)
{
}

void oClass1b3aImpactSlotNoOp_Metropolis(void)
{
}

void vaPartType6eColorJitterSlotNoOp_Metropolis(void)
{
}

/* metropolisRecoveredDirectCall_00483088  12 bytes / 3 instructions
 * proposed : mobyFlagBeBit2  == metropolisRecoveredDirectCall_00483088 0x483088
 * evidence : one byte load, one mask, returned; sole caller is
 *            `effectOClass1b3aUpdateMotionAndImpact`.
 * contract : (Moby *moby) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0xbe` is unnamed elsewhere in the tree
 *
 * ## IT RETURNS 4, NOT 1
 *
 *     lbu  $2,190($4)
 *     jr   $31
 *       andi $2,$2,0x4
 *
 * The mask is the return value, so a set bit yields **4**. Any caller writing
 * `if (f(m) == 1)` is wrong; `if (f(m))` is right. Predicates in this tier are frequently
 * mask-valued rather than boolean -- do not normalise them to 0/1.
 *
 * The mask sits in the `jr` delay slot, so the whole body executes after the return is issued.
 */
int mobyFlagBeBit2_Metropolis(void *moby)
{
    return *((unsigned char *)moby + MOBY_FLAG_BE) & 0x4;
}

/* metropolisRecoveredDirectCall_004c4038  12 bytes / 3 instructions
 * proposed : quadWordCopy  == metropolisRecoveredDirectCall_004c4038 0x4c4038
 * evidence : a single `lq`/`sq` pair from `$5` to `$4`; sole caller `effectOClass0d4eUpdate`.
 * contract : (void *dst, const void *src) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `lq`/`sq` ARE INTEGER 128-BIT MOVES, NOT COP2 -- THIS IS NOT A DECLINE
 *
 *     lq $2,0($5)
 *     jr $31
 *       sq $2,0($4)
 *
 * Easy to mistake for VU work because of the width. `lq`/`sq` are core EE integer instructions and
 * a 128-bit struct assignment expresses them, exactly as the Task 13 quad copies do. Contrast
 * `0x451f10` below, which *is* a decline because `vmaxw` has no C form.
 *
 * The destination is the **first** argument and the source the second -- the opposite of the
 * `lq`/`sq` reading order in the listing. Getting this backwards silently swaps a copy.
 */
void quadWordCopy_Metropolis(void *dst, const void *src)
{
    *(Task16QuadWord *)dst = *(const Task16QuadWord *)src;
}

/* metropolisRecoveredDirectCall_004174e8  16 bytes / 4 instructions
 * proposed : mobyOClassIsHeldVisualRange  == metropolisRecoveredDirectCall_004174e8 0x4174e8
 * evidence : sole caller `weaponPickupEnsureLinkedHeldVisual` uses it to decide whether a linked
 *            held visual is needed; the test covers eight consecutive oclasses.
 * contract : (Moby *moby) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the eight oclasses are a contiguous block by construction, but what they are is not
 *            visible here
 *
 * ## THE RANGE TEST IS THE SUBTRACT-AND-COMPARE IDIOM, AND THE BOUNDS ARE HEX-NEIGHBOURS
 *
 *     lhu   $2,170($4)          ; oClass, UNSIGNED halfword
 *     addiu $2,$2,-6842
 *     jr    $31
 *       sltiu $2,$2,8           ; unsigned compare
 *
 * `6842` is `0x1ABA`, so this is `0x1ABA <= oClass <= 0x1AC1` -- eight consecutive oclasses. The
 * decimal in the disassembly hides that completely; always convert the constant before reading a
 * range test.
 *
 * The same GCC idiom as the `(state + 3) < 2` pair in Task 13, but with a wide span, which is why
 * it survives as one `addiu` rather than two compares.
 *
 * `lhu` not `lh`: the oclass is unsigned here, while `effect109dGroupCanAddChild` reads the same
 * field with `lh`. Both appear; the sign matters only above 0x7fff.
 */
int mobyOClassIsHeldVisualRange_Metropolis(void *moby)
{
    unsigned short oClass = *(unsigned short *)((unsigned char *)moby + MOBY_OCLASS);

    return (unsigned int)(oClass - 0x1ABAu) < 8u;
}

/* metropolisRecoveredDirectCall_004c3d00  16 bytes / 4 instructions
 * proposed : shieldEffectClearSlots  == metropolisRecoveredDirectCall_004c3d00 0x4c3d00
 * evidence : sole caller `shieldEffectUpdate`; it clears two adjacent words and nothing else.
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both globals are unnamed elsewhere; the shield attribution is the caller's
 *
 * ## TWO ADJACENT WORDS, TWO DIFFERENT ADDRESSING MODES
 *
 *     lui $1,0x25
 *     sw  $0,-28160($1)      ; 0x249200  -- absolute
 *     jr  $31
 *       sw $0,4292($28)      ; 0x249204  -- runtime gp-relative ($gp = 0x248140)
 *
 * The reconstruction linker uses a synthetic `_gp = 0x1dc8b0`, so the extern
 * fragment assigns this symbol `0x1dd974` to emit the same `+0x10c4` immediate.
 * Runtime semantics still use the overlay `$gp = 0x248140` and target
 * `0x249204`; do not confuse the relocation anchor with the runtime address.
 *
 * The second store is in the `jr` delay slot.
 */
void shieldEffectClearSlots_Metropolis(void)
{
    g_shieldEffectSlotA[0] = 0;
    g_shieldEffectSlotB = 0;
}

/* metropolisRecoveredDirectCall_003e7550  20 bytes / 5 instructions
 * proposed : quadWordLoadDiscard  == metropolisRecoveredDirectCall_003e7550 0x3e7550
 * evidence : it reads a quadword through `$4`, stores it into a stack slot, and tears the frame
 *            down without reading it back. Callers are `effect109dDeferredTargetSearch` and
 *            `effect109dProcessActorEvents`.
 * contract : (const void *src) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT DOES NOTHING OBSERVABLE -- BUT IT IS NOT A NO-OP
 *
 *     lq    $2,0($4)
 *     addiu $29,$29,-16
 *     sq    $2,0($29)
 *     jr    $31
 *       addiu $29,$29,16
 *
 * A 16-byte frame is opened, the quadword is written into it, and the frame is closed in the `jr`
 * delay slot. Nothing reads the slot. The **only** externally visible effect is the load through
 * `$4`, which faults on a null or misaligned pointer.
 *
 * So this is distinct from the empty stubs above: a caller relying on it as a null check or an
 * alignment trap would still be served. More likely it is a body that was emptied down to its
 * argument evaluation -- the load survived because the compiler could not prove `$4` safe to
 * ignore, while everything downstream was removed.
 *
 * `sq` requires a 16-byte-aligned address; `$29` is aligned by the ABI, so only `$4` can fault.
 *
 * Two callers, both in the 109d actor path. Reproduce the frame -- writing an empty body emits
 * two instructions, not five.
 */
void quadWordLoadDiscard_Metropolis(const void *src)
{
    volatile Task16QuadWord scratch;

    scratch = *(const Task16QuadWord *)src;
}

/* metropolisRecoveredDirectCall_00476400  24 bytes / 6 instructions
 * proposed : particleBurstStateInit  == metropolisRecoveredDirectCall_00476400 0x476400
 * evidence : sole caller `effectEmitDirectionalParticleBurst` calls it to prime a state block
 *            before emitting; the field pattern matches `effectSpawnLinkedStateObject`
 *            (Task 13 batch 109).
 * contract : (unsigned char *state, int a, int b, float f) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fields are structural; only `+0x1c` is typed, by its `swc1`
 *
 * ## THE QUAD ZERO LANDS BETWEEN TWO WORD STORES, AND IT DOES NOT OVERLAP THEM
 *
 *     sw   $5,16($4)          ; +0x10 = a
 *     sq   $0,0($4)           ; +0x00..+0x0f = 0   <- 16 bytes, after the first store
 *     sw   $6,20($4)          ; +0x14 = b
 *     swc1 $f12,28($4)        ; +0x1c = f          (float)
 *     jr   $31
 *       sw $0,32($4)          ; +0x20 = 0
 *
 * The same interleaving as `effectSpawnLinkedStateObject` in Task 13 batch 109, which also wrote
 * the second quad first and the vector last. Nothing overlaps, but a reader who assumes the
 * zeroing happens first will misread the initialisation order -- and a reconstruction that hoists
 * the `sq` to the top schedules differently.
 *
 * `+0x18` is skipped, exactly as `+0x18` was skipped in the batch-109 sibling. Two initialisers,
 * same gap; that is a real hole in the layout rather than a coincidence.
 *
 * The float argument arrives in `$f12` while three integers occupy `$4`-`$6` -- the independent
 * integer and float argument sequences, as settled in the Task 13 handoff section 8.2.
 */
void particleBurstStateInit_Metropolis(unsigned char *state, int a, int b, float f)
{
    static const Task16QuadWord zeroQuad = { 0, 0 };

    *(int *)(state + 0x10) = a;
    *(Task16QuadWord *)(state + 0x00) = zeroQuad;   /* sq $0,0($4) */
    *(int *)(state + 0x14) = b;
    *(float *)(state + 0x1C) = f;
    *(int *)(state + 0x20) = 0;
}
