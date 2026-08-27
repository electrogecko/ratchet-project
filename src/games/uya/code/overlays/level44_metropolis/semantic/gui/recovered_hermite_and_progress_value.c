/* Recovered GUI Hermite interpolation and the progress-bar value setter (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern unsigned char g_guiAssertFile3[];     /* 0x2458a0 */
extern unsigned char g_guiAssertHermiteMsg[];/* 0x2458b8 */

extern void assertFail(const void *file, int line, const void *message); /* 0x118e98 */

/* guiHermiteInterpolate_Metropolis  0x4cbda0  228 bytes / 57 instructions
 * name     : TSV name retained -- and it is exactly right: the four basis functions
 *            below are the canonical cubic Hermite set.
 * contract : (float t, float p0, float m0, float m1, float p1) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none. Every multiply is traced to a basis function.
 *
 * ## THE ARGUMENT ORDER IS (t, p0, m0, m1, p1) -- THE LAST TWO ARE SWAPPED
 *
 * `$f15` is multiplied by `t^3 - t^2` and `$f16` by `3t^2 - 2t^3`. Those are `h11`
 * and `h01`, so the fourth argument is the **end tangent** and the fifth is the **end
 * point** -- not the (p0, m0, p1, m1) order the name suggests. Getting this wrong
 * swaps a position with a tangent and produces curves that are plausible enough to
 * ship.
 *
 *   | register | factor | basis |
 *   |---|---|---|
 *   | `$f13` p0 | `2t^3 - 3t^2 + 1` | h00 |
 *   | `$f14` m0 | `t^3 - 2t^2 + t`  | h10 |
 *   | `$f15` m1 | `t^3 - t^2`       | h11 |
 *   | `$f16` p1 | `3t^2 - 2t^3`     | h01 |
 *
 * ## h00 IS BUILT AS `p0 * (2t^3-3t^2) + p0`, NOT AS `p0 * (2t^3-3t^2+1)`
 *
 *     mul.s $f2,$f2,$f21       ; (2t^3 - 3t^2) * p0
 *     add.s $f21,$f2,$f21      ; + p0
 *
 * The `+1` is factored out of the basis and applied as an addition of `p0` itself.
 * Writing the polynomial with its constant term folded in changes the rounding.
 *
 * Likewise `h10` is `(t^3 - 2t^2) + t` -- the `+t` added to the basis, not to the
 * product -- and `h01` is `neg(2t^3) + 3t^2`, built with `neg.s` rather than a
 * subtraction.
 *
 * ## THE RANGE ASSERT USES A BRANCH-LIKELY TO SKIP ITSELF, AND `t*t` IS DUPLICATED
 *
 *     c.le.s $f0,$f20          ; 0 <= t
 *     bc1f   assert
 *     ...
 *     c.le.s $f20,$f0          ; t <= 1
 *     bc1tl  0x4cbe14
 *     mul.s  $f1,$f20,$f20     ; runs only when the assert is skipped
 *   assert: ... jal 0x118e98 (line 36) ...
 *     mul.s  $f1,$f20,$f20     ; the other copy
 *
 * Two `mul.s $f1,$f20,$f20`, one per path, because the branch-likely's delay slot had
 * to be filled. And `c.le.s` is ordered, so **a NaN `t` fails the first test and hits
 * the assert** -- unlike the `c.le.s` shield predicate in the effect cluster, where
 * unordered comparisons passed. The polarity of the branch is what decides it.
 *
 * As with the other two asserts in this cluster, execution falls through and computes
 * the result anyway.
 *
 * ## THE EPILOGUE IS INTERLEAVED WITH THE ARITHMETIC
 *
 * `ld $31,0($29)` is issued at 0x4cbe1c, twenty-four instructions before the `jr`, and
 * the five `lwc1` restores are threaded between the multiplies -- each register
 * restored on the instruction after its last use. Moving them to the bottom is
 * correct C and different code.
 */
float guiHermiteInterpolate_Metropolis(float t, float p0, float m0, float m1, float p1)
{
    float t2, t3;

    if (!(0.0f <= t && t <= 1.0f)) {
        assertFail(g_guiAssertFile3, 36, g_guiAssertHermiteMsg);  /* falls through */
    }
    t2 = t * t;
    t3 = t2 * t;

    return (p0 * (2.0f * t3 - 3.0f * t2) + p0)
         + m0 * ((t3 - 2.0f * t2) + t)
         + m1 * (t3 - t2)
         + p1 * (-(2.0f * t3) + 3.0f * t2);
}

/* guiProgressBarBehaviorSetCurrentValue_Metropolis  0x4c6388  296 bytes / 74 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, unsigned int value) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## EVERY INTEGER HERE IS CONVERTED AS **UNSIGNED**
 *
 * Four times over, this sequence appears:
 *
 *     bltz $6,slow
 *     mtc1 $6,$f0 / cvt.s.w $f0,$f0        ; fast path: plain signed convert
 *     beqz $0,join
 *   slow:
 *     srl  $3,$6,0x1 / andi $2,$6,0x1 / or $2,$2,$3
 *     mtc1 $2,$f0 / cvt.s.w $f0,$f0 / add.s $f0,$f0,$f0
 *
 * That is GCC's canonical `(unsigned int) -> float`: values with the top bit set are
 * halved with the low bit ORed back in (so the rounding is preserved), converted, and
 * doubled. **All four fields are `unsigned int`**, and the clamp above them uses
 * `sltu`. A signed reading of any of them changes behaviour above 2^31.
 *
 * ## THE CLAMP IS `movz`, AND IT SELECTS THE VALUE WHEN THE COMPARE IS *FALSE*
 *
 *     sltu $2,$6,$5            ; max < value
 *     daddu $7,$6,$0           ; assume max
 *     movz $7,$5,$2            ; WRITES WHEN $2 IS ZERO -> take value when it fits
 *
 * so `$7 = min(value, max)`. Reading `movz` as move-if-nonzero inverts the clamp and
 * lets the bar overshoot exactly when it should be pinned.
 *
 * The `movz` sits in the **delay slot** of the `bltz` that chooses the conversion
 * path, so the clamp is resolved before either conversion begins.
 *
 * ## A ZERO MAXIMUM WRITES ZERO AND RETURNS, THROUGH A SEPARATE STORE
 *
 *     c.eq.s $f0,$f1           ; maxF == 0.0
 *     bc1f   continue
 *     lw   $2,4($4)
 *     jr   $31
 *     swc1 $f1,0($2)           ; store the SAME $f1 that was the comparison's zero
 *
 * No divide is attempted. The zero written is the register used as the comparison
 * operand, not a freshly built constant.
 *
 * ## THE MAXIMUM IS LOADED AND CONVERTED TWICE
 *
 * `lw $6,52($4)` at the top for the clamp and the zero test, and `lw $2,52($4)` again
 * at 0x4c6408/0x4c6428 for the divisor -- each with its own full unsigned-convert
 * sequence. Two identical conversions of one field, ~14 instructions apart.
 *
 * ## objdump ELIDES TWO `nop`s INSIDE THIS FUNCTION
 *
 * Listed 72 instructions against `296 / 4 = 74`. The gap is between `lw $2,48($4)` at
 * 0x4c6460 and `div.s` at 0x4c646c -- two zero words. This is one of the nine
 * functions the pre-batch triage flagged for elision; the missing instructions are
 * `nop`s covering the load-use and divide latency.
 *
 * The final result is `(min(value,max) / max) * field(+0x30)` -- `+0x30` and `+0x34`
 * being the two words `guiProgressBarBehaviorInit` writes, with `+0x34` defaulting
 * to 100.
 */
void guiProgressBarBehaviorSetCurrentValue_Metropolis(void *behaviour,
                                                      unsigned int value)
{
    char *b = (char *)behaviour;
    unsigned int max = *(unsigned int *)(b + 0x34);
    unsigned int clamped = (max < value) ? max : value;   /* movz */
    float *slot;
    float ratio;

    if ((float)max == 0.0f) {
        *(*(float **)(b + 4)) = 0.0f;
        return;
    }
    slot = *(float **)(b + 4);
    ratio = (float)clamped / (float)*(unsigned int *)(b + 0x34);   /* reloaded */
    *slot = ratio * (float)*(unsigned int *)(b + 0x30);
}
