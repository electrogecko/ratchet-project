/* Recovered direct-call vector jitter and burst-parameter setup (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern float randomFloatRange_Metropolis(float lo, float hi);   /* 0x474788 */
extern void  effectCommitBurstParams_Metropolis(void);          /* 0x448e00 */

extern unsigned char g_burstParams[];   /* 0x259980 */

#define BP_FLAG_228   0x0228
#define BP_SPEED      0x022C
#define BP_ALPHA      0x0238
#define BP_LIFETIME   0x023C
#define BP_COLOUR_R   0x0250
#define BP_COLOUR_G   0x0254
#define BP_COLOUR_B   0x0258

#define MOBY_BURST_F  0x0048
#define MOBY_BURST_N  0x004C

/* metropolisRecoveredDirectCall_0047b998  128 bytes / 32 instructions
 * proposed : vectorAddUniformJitter  == metropolisRecoveredDirectCall_0047b998 0x47b998
 * evidence : three `randomFloatRange(-r, +r)` calls, one added into each component; callers are
 *            `holoshieldDamagedDrawOrInit` and `hovershipUpdateJointEffects`.
 * contract : (float *vector, float range) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## ASCENDING COMPONENTS -- THE EXCEPTION TO THIS TIER'S RULE
 *
 * Offsets run `0, 4, 8`. Every other multi-component construct found so far walks **backwards**:
 * `eulerAddWrapped` (batch 16) does `8, 4, 0`, and the reset loops of batches 2, 9 and 19 all
 * descend. This one does not.
 *
 * That matters because "descending is the default" was becoming a safe assumption. It is not --
 * check the offsets every time. The difference here is that each component's result feeds a
 * separate call, so there is no loop to reverse.
 *
 * ## EACH STORE LANDS IN THE NEXT CALL'S DELAY SLOT
 *
 *     jal randomFloatRange
 *       swc1 $f1,0($16)        ; the PREVIOUS component's result
 *
 * The add for component *i* is issued, then its store is scheduled into the `jal` that starts
 * component *i+1*. Three calls, three stores, and only the last one sits outside a delay slot --
 * where it lands *after* the epilogue has already begun restoring `$f20`/`$f21` and `$31`.
 *
 * A reconstruction written as three independent statements will not interleave; this is one of
 * the clearest cases in the tier where the C is obvious and the schedule is not.
 *
 * ## The range is negated once and both bounds are held in callee-saved registers
 *
 * `$f21 = range`, `$f20 = -range`, and both survive all three calls. Recomputing `-range` per call
 * would need three `neg.s` instructions instead of one.
 */
void vectorAddUniformJitter_Metropolis(float *vector, float range)
{
    vector[0] = vector[0] + randomFloatRange_Metropolis(-range, range);
    vector[1] = vector[1] + randomFloatRange_Metropolis(-range, range);
    vector[2] = vector[2] + randomFloatRange_Metropolis(-range, range);
}

/* metropolisRecoveredDirectCall_003ee808  120 bytes / 30 instructions
 * proposed : effectConfigureModeBurstParams  == metropolisRecoveredDirectCall_003ee808 0x3ee808
 * evidence : sole caller `effectOClass0d4eEmitModeBursts`; it primes a global parameter block and
 *            immediately calls `0x448e00` to consume it.
 * contract : (Moby *moby, float scale) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the block's field names below are inferred from their values (three 255s that look
 *            like a colour, a 255.0f, a 100.0f); nothing here confirms them
 *
 * ## PARAMETERS GO THROUGH A GLOBAL BLOCK, NOT ARGUMENTS
 *
 * Seven fields of `0x259980` are written and then `0x448e00` is called with **no arguments at
 * all** -- its `jal` delay slot carries the seventh store. So the block is the calling convention.
 * Anything that reads `0x259980` between the stores and the call sees a half-built configuration.
 *
 * This is the same shape as the GIF-packet initialisers in Task 13 (`vaSetupEffectTex` and its
 * filler): a global staging area consumed by a separate committer.
 *
 * ## THE SCALE IS MULTIPLIED BY TWO SEPARATE CONSTANTS, NOT ONE
 *
 *     $f0 = scale * 1024.0f;     /- 0x44800000 -/
 *     $f0 = $f0   * 0.4f;        /- 0x3ecccccd -/
 *
 * `409.6f` is the same value in one multiply. Both constants are built with `lui`(+`ori`) and
 * `mtc1`. Second instance of the do-not-fold rule after `cameraSetAngularRates` (batch 17), and
 * the same reasoning: two `mul.s` do not become one.
 *
 * Note `0.4f` needs `lui` + `ori` because its low half is non-zero, while `1024.0f`, `255.0f` and
 * `100.0f` are all `lui`-only -- their mantissas are zero in the low sixteen bits.
 *
 * ## The moby gets the raw scale, the block gets the scaled one
 *
 * `moby[+0x48] = scale` stores the **unmodified** argument while the block receives
 * `scale * 409.6f`. Two destinations, two different values, from one parameter -- the same trap as
 * the reciprocal in batch 11 and the complement in batch 18. `moby[+0x4c]` is a literal 30.
 */
void effectConfigureModeBurstParams_Metropolis(void *moby, float scale)
{
    unsigned char *m = (unsigned char *)moby;

    *(int *)(m + MOBY_BURST_N) = 30;
    *(float *)(m + MOBY_BURST_F) = scale;

    *(int *)(g_burstParams + BP_COLOUR_B) = 255;
    *(float *)(g_burstParams + BP_ALPHA) = 255.0f;
    *(float *)(g_burstParams + BP_SPEED) = scale * 1024.0f * 0.4f;
    *(float *)(g_burstParams + BP_LIFETIME) = 100.0f;
    *(int *)(g_burstParams + BP_FLAG_228) = 0;
    *(int *)(g_burstParams + BP_COLOUR_R) = 255;
    *(int *)(g_burstParams + BP_COLOUR_G) = 255;

    effectCommitBurstParams_Metropolis();
}
