/* Recovered direct-call arena init and clamped fade store (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void memFill32_Metropolis(void *dst, int value, int words);   /* 0x451c90 */

extern unsigned char *g_arenaBase;      /* 0x2485fc, absolute */
extern int            g_arenaCounterA;  /* 0x248600, absolute */
extern int            g_arenaCounterB;  /* 0x248604, GP-RELATIVE ($gp + 1220) */
extern unsigned char *g_arenaCursor;    /* 0x248608, absolute */
extern unsigned char *g_arenaEnd;       /* 0x24860c, absolute */

extern float g_attachedFade[];    /* 0x243800, four words */
extern int   g_attachedState[];   /* 0x243810, four words */

/* metropolisRecoveredDirectCall_0046a878  104 bytes / 26 instructions
 * proposed : arenaInitReturningAlignedEnd  == metropolisRecoveredDirectCall_0046a878 0x46a878
 * evidence : sole caller `levelLoadIngestRuntimePackage`; it publishes base/cursor/end for a
 *            region, zeroes two counters, clears it with `memFill32`, and returns the end rounded
 *            up to a 64-byte boundary.
 * contract : (int words, unsigned char *base) -> unsigned int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the five globals are unnamed elsewhere; "arena" is the shape -- base, cursor, end and
 *            two counters written together is an allocator, but nothing here allocates
 *
 * ## THE ARGUMENT ORDER IS (count, base), NOT (base, count)
 *
 *     daddu $3,$5,$0        ; base is in $5
 *     sll   $6,$4,0x2       ; $4 is a WORD count, scaled by 4
 *     addu  $2,$3,$6        ; end = base + words * 4
 *
 * `$4` -- the first argument -- is the length, and `$5` is the pointer. That is the reverse of the
 * conventional order and of every other pointer-taking entry in this tier. It also means the
 * length is in **words**, not bytes: the caller's number is multiplied by four before it becomes
 * an address.
 *
 * ## FOUR ADJACENT GLOBALS, THREE ADDRESSED ABSOLUTELY AND ONE THROUGH `$gp`
 *
 *     sw $2,-31220($1)      ; 0x24860c  lui   -- end
 *     sw $3,-31236($1)      ; 0x2485fc  lui   -- base
 *     sw $3,-31224($1)      ; 0x248608  lui   -- cursor
 *     sw $0,-31232($1)      ; 0x248600  lui   -- counter A
 *     sw $0,1220($28)       ; 0x248604  $gp   -- counter B
 *
 * Five words spanning `0x2485fc`-`0x24860c`, written in one basic block, and exactly one of them
 * goes through `$gp`. **Sixth sighting** of the split-addressing tell and the largest cluster yet:
 * four `lui` sequences that could have shared a base register, plus one gp-relative store. Each
 * `lui` is even re-materialised into `$1` separately rather than reused.
 *
 * That pattern is now reliable enough to state as a rule: **adjacent globals written in one block
 * with mixed addressing were declared as separate symbols, not as a struct.**
 *
 * ## The rounding is up to 64, and it uses the *stored* end
 *
 *     lw    $3,-31220($3)   ; re-loads 0x24860c rather than reusing $2
 *     addiu $3,$3,63
 *     and   $2,$3,0xffffffc0
 *
 * The end is written, then read back, then rounded -- a redundant load that must be reproduced.
 * The mask is built with `lui 0xffff` + `ori 0xffc0`; `0xffffffc0` has bit 31 set, so it cannot be
 * an `addiu` immediate, which is the same sign-extension constraint recorded in batches 4 and 12.
 *
 * `memFill32(base, 0, 0)` is called with a **zero** word count in the `jal` delay slot
 * (`$5 = 0` set earlier, and the delay slot carries the counter-B store). So the fill clears
 * nothing -- the arguments say base, value 0, length 0. Either the length is supplied through a
 * global the callee reads, or this call is vestigial. Flagged, not resolved.
 */
unsigned int arenaInitReturningAlignedEnd_Metropolis(int words, unsigned char *base)
{
    g_arenaEnd = base + words * 4;
    g_arenaBase = base;
    g_arenaCursor = base;
    g_arenaCounterA = 0;
    g_arenaCounterB = 0;

    memFill32_Metropolis(base, 0, 0);

    return ((unsigned int)g_arenaEnd + 63) & 0xFFFFFFC0u;
}

/* metropolisRecoveredDirectCall_0049f7f8  92 bytes / 23 instructions
 * proposed : attachedMobySetInvertedFadeAndState  == metropolisRecoveredDirectCall_0049f7f8 0x49f7f8
 * evidence : sole caller `attachedMobyParentUpdate`; it stores `1 - x` clamped to [0,1] into a
 *            per-slot float array and stamps a constant `2` into the parallel int array.
 * contract : (int slot, float x) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two arrays are four words apart at `0x243800`/`0x243810`, so four slots; nothing
 *            here names either
 *
 * ## IT STORES THE COMPLEMENT, NOT THE ARGUMENT
 *
 *     sub.s $f12,$f0,$f12       ; $f0 = 1.0f  ->  x = 1.0f - x
 *
 * The inversion happens before anything else and overwrites the argument register, so the stored
 * value is `1 - x`. Same trap as the reciprocal in batch 11: a reader skimming for `$f12` at the
 * store sees the parameter name and misses the transform.
 *
 * ## THE TWO CLAMP HALVES USE OPPOSITE BRANCH FORMS
 *
 *     c.lt.s $f0,$f12          ; 1.0 < v
 *     bc1f   0x49f824
 *       swc1 $f12,0($2)        ; non-likely: v is stored on BOTH paths
 *     swc1   $f0,0($2)         ; then overwritten with 1.0 when it was too big
 *     ...
 *     c.lt.s $f0,$f1           ; v < 0.0
 *     bc1tl  0x49f840
 *       swc1 $f1,0($2)         ; LIKELY: 0.0 stored only when taken
 *
 * The upper clamp writes twice on one path; the lower writes conditionally through an annulled
 * slot. Two idioms for one `clamp(v, 0, 1)` in twelve instructions -- exactly the asymmetry
 * `approachClampedReturningRemainder` showed in batch 15 with a branch and a `movn`. **This
 * codebase does not have one clamp idiom; it has several, and they are not interchangeable.**
 *
 * The lower bound also re-loads the value from memory (`lwc1 $f0,0($2)`) rather than reusing the
 * register, because the upper clamp may have overwritten it.
 *
 * ## The state array is stamped unconditionally with 2
 *
 * `0x243810` gets a literal `2` for the same slot, from the `jr` delay slot, whatever the fade
 * value turned out to be. The two arrays are sixteen bytes apart, so both are four entries -- one
 * per player.
 */
void attachedMobySetInvertedFadeAndState_Metropolis(int slot, float x)
{
    float v = 1.0f - x;

    g_attachedFade[slot] = v;
    if (1.0f < v) {
        g_attachedFade[slot] = 1.0f;
    }
    if (g_attachedFade[slot] < 0.0f) {
        g_attachedFade[slot] = 0.0f;
    }
    g_attachedState[slot] = 2;
}
