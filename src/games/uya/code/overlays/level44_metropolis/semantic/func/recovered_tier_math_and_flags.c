/* Recovered direct-call scalar math, flag setters and pose latches (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

#define MOBY_FLAG_BE     0x00BE   /* byte -- bit 2 read by 0x483088, written here */

#define PL_SOURCE_QUAD   0x00A0
#define PL_LATCHED_QUAD  0x1DC0
#define PL_SEAT_FLAG_A   0x2348
#define PL_SEAT_FLAG_B   0x234C

/* metropolisRecoveredDirectCall_00483068  32 bytes / 8 instructions
 * proposed : mobySetFlagBeBit2  == metropolisRecoveredDirectCall_00483068 0x483068
 * evidence : it sets or clears exactly the bit that `mobyFlagBeBit2`
 *            (`metropolisRecoveredDirectCall_00483088`, batch 5) reads, at the same `+0xbe`.
 *            Sole caller `effectOClass1b3aUpdateMotionAndImpact` calls both.
 * contract : (Moby *moby, int set) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE GETTER AND SETTER ARE SEPARATE TIER ENTRIES, TWENTY BYTES APART
 *
 * `0x483068` writes the bit; `0x483088` reads it. Both are unnamed recovered-call entries, both
 * are called by the same function, and they are adjacent in memory. Finding one gives the other
 * for free -- **when a tier entry touches a field, sweep its neighbours for the counterpart
 * before treating either in isolation.**
 *
 * That pairing is also what raises the confidence here from medium to high: `+0xbe` bit 2 now has
 * a reader and a writer that agree, which is the same standard Task 13 applied to the
 * obfuscated-field scheme.
 *
 * ## THE LOAD IS SHARED BY BOTH ARMS VIA THE DELAY SLOT
 *
 *     beqz $5,0x48307c
 *       lbu $2,190($4)        ; delay slot: runs on both paths
 *     ori  $2,$2,0x4
 *     jr   $31
 *       sb  $2,190($4)
 *   0x48307c:
 *     andi $2,$2,0xfb
 *     jr   $31
 *       sb  $2,190($4)
 *
 * One load, two arms, and **two separate `jr`+`sb` epilogues** -- the store is duplicated rather
 * than shared through a join. Writing this as a single store after an `if` produces one epilogue
 * and will not match.
 *
 * `0xfb` is `~0x4` in a byte; the mask is written narrow because the field is a byte.
 */
void mobySetFlagBeBit2_Metropolis(void *moby, int set)
{
    unsigned char *flag = (unsigned char *)moby + MOBY_FLAG_BE;

    if (set) {
        *flag = (unsigned char)(*flag | 0x04);
    } else {
        *flag = (unsigned char)(*flag & 0xFB);
    }
}

/* metropolisRecoveredDirectCall_004363d0  28 bytes / 7 instructions
 * proposed : lerpf  == metropolisRecoveredDirectCall_004363d0 0x4363d0
 * evidence : the body is exactly `a * (1 - t) + b * t`; sole caller
 *            `ambientBuildScaledDirectionTransform`.
 * contract : (float a, float b, float t) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A PLAIN LINEAR INTERPOLATION, AND THE FORM MATTERS
 *
 *     $f13 = b * t
 *     $f1  = 1.0 - t
 *     $f0  = a * $f1
 *     return $f0 + $f13
 *
 * `a*(1-t) + b*t`, **not** the algebraically equal `a + (b-a)*t`. The two differ in rounding and
 * in instruction count, so the form is load-bearing for a byte match. The `1.0` is built with
 * `lui 0x3f80` + `mtc1` rather than loaded from a pool, and the final `add.s` sits in the `jr`
 * delay slot.
 *
 * Three floats arrive in `$f12`-`$f14` with no integer arguments at all -- a clean example of the
 * independent float sequence from the Task 13 handoff section 8.2.
 *
 * Worth noting this is a *generic* helper reached by direct call rather than by name. Other
 * callers may exist that the objdump `jal` scan cannot see if they go through a pointer.
 */
float lerpf_Metropolis(float a, float b, float t)
{
    return a * (1.0f - t) + b * t;
}

/* metropolisRecoveredDirectCall_003e7cf0  32 bytes / 8 instructions
 * proposed : negatedStepPerSegment  == metropolisRecoveredDirectCall_003e7cf0 0x3e7cf0
 * evidence : sole caller `effect109dRefreshTimedPathTarget` uses the result to advance a timed
 *            path; the body is `-value / (float)(count - 1)`.
 * contract : (int count, float value) -> float
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "segment" is inferred from the `count - 1` shape, which is the standard
 *            fencepost for N points spanning N-1 intervals
 *
 * ## IT DIVIDES BY `count - 1`, AND NOTHING GUARDS `count == 1`
 *
 *     addiu   $4,$4,-1
 *     neg.s   $f12,$f12
 *     mtc1    $4,$f0
 *     cvt.s.w $f0,$f0
 *     div.s   $f0,$f12,$f0
 *
 * A count of 1 divides by zero; a count of 0 divides by -1 and silently flips the sign back.
 * Neither is checked here, so the caller must guarantee `count >= 2`.
 *
 * ## The negation is of the VALUE, not the result
 *
 * `neg.s $f12,$f12` happens *before* the division, so this is `(-value) / n` rather than
 * `-(value / n)`. Identical in IEEE arithmetic for finite operands, but the instruction order is
 * fixed and a reconstruction that negates the quotient emits the `neg.s` after the `div.s`.
 *
 * ## `mtc1` then `cvt.s.w` -- the *other* direction from batch 3/4
 *
 * Batches 3 and 4 found `lwc1` + `cvt.s.w` reading an `int` **global** through the FPU. Here the
 * integer is already in a register, so it is moved with `mtc1` and converted. Same conversion,
 * different source; do not read the `mtc1` form as evidence about a global's type.
 *
 * The `jr` delay slot is a bare `nop` -- there is nothing left to schedule after the divide.
 */
float negatedStepPerSegment_Metropolis(int count, float value)
{
    return (-value) / (float)(count - 1);
}

/* metropolisRecoveredDirectCall_004e4ff8  24 bytes / 6 instructions
 * proposed : playerLatchVehicleSeatPose  == metropolisRecoveredDirectCall_004e4ff8 0x4e4ff8
 * evidence : both callers are `vehicleChildUpdateActivePilot` and
 *            `vehicleChildUpdateSeatInteractions`; it snapshots a quadword and raises two flags.
 * contract : (unsigned char *player) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0xa0` and `+0x1dc0` are structural -- nothing here says what the quadword is, and
 *            the two flags are unnamed elsewhere in the tree
 *
 * ## A QUADWORD SNAPSHOT PLUS TWO FLAGS, AND THE ORDER IS INTERLEAVED
 *
 *     lq $2,160($4)          ; read  +0x00a0
 *     addiu $3,$0,1
 *     sw $3,9036($4)         ; +0x234c = 1
 *     sq $2,7616($4)         ; write +0x1dc0
 *     jr $31
 *       sw $3,9032($4)       ; +0x2348 = 1
 *
 * The first flag is set **between** the quad load and the quad store, and the second lands in the
 * `jr` delay slot. Both come from one register holding `1`. A reconstruction that groups the two
 * flag stores together schedules differently.
 *
 * The offsets place this inside the player structure (stride `0x4500`, pinned in Task 13), so the
 * argument is a player rather than the vehicle -- despite both callers being `vehicleChild*`.
 *
 * Two flags set to the same value from one register, never cleared here. Whatever consumes
 * `+0x2348`/`+0x234c` must clear them, or they latch for the session.
 */
void playerLatchVehicleSeatPose_Metropolis(unsigned char *player)
{
    Task16QuadWord pose = *(const Task16QuadWord *)(player + PL_SOURCE_QUAD);

    *(int *)(player + PL_SEAT_FLAG_B) = 1;
    *(Task16QuadWord *)(player + PL_LATCHED_QUAD) = pose;
    *(int *)(player + PL_SEAT_FLAG_A) = 1;
}
