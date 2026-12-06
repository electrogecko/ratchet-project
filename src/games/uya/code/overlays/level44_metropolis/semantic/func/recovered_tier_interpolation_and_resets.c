/* Recovered direct-call cubic interpolation, a record reset and a fifth DMA wait (Task 16,
 * unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

#define DMA_STATUS_BUSY   0x0100

#define PL_STORED_WORD    0x0368
#define PL_TRAILING_HALF  0x036C   /* short */
#define PL_RECORD_FIRST   0x0042
#define PL_RECORD_STRIDE  80
#define PL_RECORD_COUNT   10

/* metropolisRecoveredDirectCall_00475208  56 bytes / 14 instructions
 * proposed : cubicInterpolate4Point  == metropolisRecoveredDirectCall_00475208 0x475208
 * evidence : the body is the textbook four-point cubic in its standard coefficient form; both
 *            callers (`cameraUpdateForwardProjectionRequest`, `cameraUpdateScriptedMode`) are
 *            spline-driven camera paths.
 * contract : (float p0, float p1, float p2, float p3, float t) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT IS THE STANDARD 4-POINT CUBIC, COEFFICIENT FOR COEFFICIENT
 *
 *     a0 = p3 - p2 - p0 + p1
 *     a1 = p0 - p1 - a0
 *     a2 = p2 - p0
 *     a3 = p1
 *     return a0*t^3 + a1*t^2 + a2*t + a3
 *
 * Every one of those falls straight out of the assembly: `$f1 = p0-p1`, `$f0 = (p3-p2)-(p0-p1)`
 * which is `a0`, `$f1 = (p0-p1) - a0` which is `a1`, and `$f14 = (p2-p0)*t` which is `a2*t`. The
 * result is accumulated `a0*t^3 + a1*t^2`, then `+ a2*t`, then `+ p1` in the `jr` delay slot.
 *
 * Interpolation is between **p1 and p2**, with p0 and p3 as the surrounding tangent samples --
 * the usual convention. A caller passing the four points in path order gets the segment between
 * the middle two.
 *
 * ## The powers of t are built once and shared
 *
 *     $f3 = t * t         (t^2)
 *     $f2 = $f3 * t       (t^3)
 *
 * Both are computed early and reused, interleaved with the coefficient subtractions rather than
 * grouped. Writing the polynomial as a Horner chain (`((a0*t + a1)*t + a2)*t + a3`) is
 * algebraically equal, cheaper, and **will not match** -- this is the explicit-powers form.
 *
 * ## Five float arguments, no integer arguments at all
 *
 * `$f12`-`$f16`. Consistent with the independent float sequence settled in the Task 13 handoff
 * section 8.2, and a clean counter-example to any lingering idea that floats spill to integer
 * registers.
 */
float cubicInterpolate4Point_Metropolis(float p0, float p1, float p2, float p3, float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float a0 = (p3 - p2) - (p0 - p1);
    float a1 = (p0 - p1) - a0;
    float a2 = p2 - p0;

    return a0 * t3 + a1 * t2 + a2 * t + p1;
}

/* metropolisRecoveredDirectCall_00537fb0  48 bytes / 12 instructions
 * proposed : playerResetRecordSentinels  == metropolisRecoveredDirectCall_00537fb0 0x537fb0
 * evidence : sole caller `playerReset`; it stamps `0xff` into one byte of each of ten fixed-stride
 *            records and clears a trailing halfword.
 * contract : (unsigned char *player, int value) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the records are structural -- 10 entries of 80 bytes is read off the loop, and what
 *            they hold is not visible here
 *
 * ## TEN RECORDS OF EIGHTY BYTES, STAMPED BACKWARDS WITH `0xff`
 *
 *     p = player + 786;          /- 0x312, the LAST record's byte -/
 *     i = 9;
 *     do { *p = 0xff; i--; p -= 80; } while (i >= 0);
 *
 * The bytes land at `+0x42`, `+0x92`, ... `+0x312` -- ten entries, stride `0x50`. As with
 * `cameraResetPlayerSlotRecords` (batch 2) and `effectChildListClear` (Task 13), the loop runs
 * **downwards**, so the array's base offset `+0x42` never appears as a literal; only
 * `player + 786` does. Grepping for the base will not find this function.
 *
 * `0xff` as the fill is the same "none" sentinel `mobyClassTailEntryEnabled` tests for
 * (`entry[1] != 0xff`, batch 8). Consistent across the tier: `0xff` means empty, `0` does not.
 *
 * ## THIRD SIGHTING OF THE `...` ELISION
 *
 * The listing shows 10 instructions for a 48-byte body; the two missing words at
 * `0x537fc8`-`0x537fcc` are `nop`s inside the loop. After `0x439670` (batch 2) and the DMA-wait
 * family (batches 7-8) this is routine: **always check the instruction count against
 * `size / 4`.**
 *
 * ## The two scalar stores bracket the loop
 *
 * `player[+0x368] = value` happens before the loop; `player[+0x36c] = 0` is a **halfword** store
 * in the `jr` delay slot. The argument `$5` is used once, immediately, and never again -- so a
 * reconstruction that keeps it live across the loop allocates differently.
 */
void playerResetRecordSentinels_Metropolis(unsigned char *player, int value)
{
    unsigned char *p = player + PL_RECORD_FIRST + (PL_RECORD_COUNT - 1) * PL_RECORD_STRIDE;
    int i = PL_RECORD_COUNT - 1;

    *(int *)(player + PL_STORED_WORD) = value;
    do {
        *p = 0xFF;
        i--;
        p -= PL_RECORD_STRIDE;
    } while (i >= 0);
    *(short *)(player + PL_TRAILING_HALF) = 0;
}

/* metropolisRecoveredDirectCall_004bf550  40 bytes / 10 instructions
 * proposed : gfxWaitDmaChannelIdleE  == metropolisRecoveredDirectCall_004bf550 0x4bf550
 * contract : (volatile unsigned char *registerBase) -> void
 * confidence: medium-high
 * matchable: NO -- hand-written assembly
 * risks    : as batches 7-8
 *
 * ## A FIFTH MEMBER OF THE DMA-WAIT FAMILY, AND ITS CALLER IS ALSO IN THIS TIER
 *
 * Offset `-0x2c00`, identical otherwise. What distinguishes it is the caller:
 * `metropolisRecoveredDirectCall_004be460`, another unnamed entry (4,336 bytes -- one of the ten
 * over 2 KB). So the family now spans five copies:
 *
 *     -0x3000 : 0x4bba5c, 0x4bce30, 0x4bd8bc
 *     -0x2c00 : 0x4bd894, 0x4bf550
 *
 * Two channels, five inlined copies of the same wait. Whoever reconstructs `0x4be460` should
 * expect this call and treat the pair of offsets as a channel selector, per batch 8.
 *
 * Same hand-written tells: `$at` as the loop variable, `lui $31,0x7000` in the `jr` delay slot,
 * three elided `nop`s spacing the poll.
 */
void gfxWaitDmaChannelIdleE_Metropolis(volatile unsigned char *registerBase)
{
    while (*(volatile int *)(registerBase - 0x2C00) & DMA_STATUS_BUSY) {
    }
}
