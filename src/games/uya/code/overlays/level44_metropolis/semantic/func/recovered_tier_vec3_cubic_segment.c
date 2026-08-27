/* Recovered direct-call 3-component cubic segment evaluation (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

/* metropolisRecoveredDirectCall_00451950  280 bytes / 70 instructions
 * proposed : vec3CubicInterpolateSegment     == metropolisRecoveredDirectCall_00451950 0x451950
 *            vec3CubicInterpolateSegmentAlt  == metropolisRecoveredDirectCall_00475240 0x475240
 * evidence : sole caller `effectMultiTargetLinkBuildSegmentPoints`; three identical cubic blocks,
 *            one per component, with `t == 0` and `t == 1` short-circuited to the segment ends.
 * contract : (float *out, const float *p0, const float *p1, const float *p2, const float *p3,
 *             float t) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## SAME POLYNOMIAL AS BATCH 9, DIFFERENT ARGUMENT CONVENTION
 *
 * `cubicInterpolate4Point` (`0x475208`, batch 9) evaluates the four-point cubic on **scalars** and
 * interpolates between its **second and third** arguments. This one evaluates the same polynomial
 * on **vectors** and interpolates between its **first and second** point arguments:
 *
 *     a0 = (p3 - p1) - (p2 - p0);
 *     a1 = (p2 - p0) - a0;
 *     a2 = p1 - p2;
 *     a3 = p0;
 *     out[i] = a0*t^3 + a1*t^2 + a2*t + a3;
 *
 * The `t == 0` and `t == 1` short-circuits confirm it: they copy `*p0` and `*p1` respectively. So
 * the segment ends are `p0`/`p1` here and `p1`/`p2` there.
 *
 * **Two functions, one formula, two conventions.** Assuming the batch-9 ordering when reading this
 * one silently swaps the segment for its neighbours' tangents. Check the degenerate cases -- they
 * are the cheapest proof of which arguments are the endpoints.
 *
 * ## AN EXACT TWIN AT 0x475240
 *
 * `metropolisRecoveredDirectCall_00475240` is **byte-for-byte identical** across all 70
 * instructions, verified opcode by opcode. Its callers are
 * `effectOClass18dfUpdateVisualRecordSegments` and `effectOClass1b3aUpdatePathVisuals`,
 * against this one's `effectMultiTargetLinkBuildSegmentPoints` -- three unrelated effect
 * paths, one duplicated curve evaluator.
 *
 * Second twin pair in the tier after `0x3cc120`/`0x4518c8` (batch 26). Both addresses are
 * referenced; do not collapse them.
 *
 * ## THE DEGENERATE CASES ARE QUADWORD COPIES, NOT COMPONENT WRITES
 *
 *     c.eq.s $f12,$f8        ; t == 0.0
 *     bc1f   ...
 *     lq $2,0($5) / sq $2,0($4)      ; copy all 16 bytes
 *
 * Both early-outs move a full quadword, so they carry the **w** component through unchanged. The
 * general path instead writes `out[3] = 0.0f` explicitly. A caller relying on `w` therefore gets
 * the source's `w` at the endpoints and zero everywhere between -- a real discontinuity in the
 * fourth component that the three interpolated ones do not have.
 *
 * `$f8` is zeroed once at entry with `mtc1 $0,$f8` and serves as both the `t == 0` comparand and
 * the `w` store, forty instructions apart.
 *
 * ## `t^2` AND `t^3` ARE COMPUTED ONCE AND SHARED ACROSS ALL THREE COMPONENTS
 *
 * `$f5 = t*t` and `$f2 = $f5*t` are built in the first block and never recomputed. But the
 * **third** block reuses `$f2` as its accumulator (`mul.s $f2,$f7,$f2`), destroying `t^3` -- safe
 * only because it is the last component. Reordering the components breaks this.
 *
 * ## The three blocks are structurally identical but not register-identical
 *
 * Each recomputes the same coefficient chain with a different register assignment, and the
 * `swc1 $f8,12($4)` that zeroes `w` is scheduled **into the middle of the third block** rather
 * than at the end. Emitting three copies of one loop body is what the compiler did; writing a
 * `for (i = 0; i < 3; i++)` produces a loop and will not match.
 */
void vec3CubicInterpolateSegment_Metropolis(float *out, const float *p0, const float *p1,
                                            const float *p2, const float *p3, float t)
{
    float t2;
    float t3;
    int i;

    if (t == 0.0f) {
        *(Task16QuadWord *)out = *(const Task16QuadWord *)p0;
        return;
    }
    if (t == 1.0f) {
        *(Task16QuadWord *)out = *(const Task16QuadWord *)p1;
        return;
    }

    t2 = t * t;
    t3 = t2 * t;

    for (i = 0; i < 3; i++) {          /* emitted as three unrolled blocks */
        float a0 = (p3[i] - p1[i]) - (p2[i] - p0[i]);
        float a1 = (p2[i] - p0[i]) - a0;
        float a2 = p1[i] - p2[i];

        out[i] = a0 * t3 + a1 * t2 + a2 * t + p0[i];
    }
    out[3] = 0.0f;
}

/* The twin. Emitted as its own 70-instruction body, not a call -- see the note above. */
void vec3CubicInterpolateSegmentAlt_Metropolis(float *out, const float *p0, const float *p1,
                                            const float *p2, const float *p3, float t)
{
    float t2;
    float t3;
    int i;

    if (t == 0.0f) {
        *(Task16QuadWord *)out = *(const Task16QuadWord *)p0;
        return;
    }
    if (t == 1.0f) {
        *(Task16QuadWord *)out = *(const Task16QuadWord *)p1;
        return;
    }

    t2 = t * t;
    t3 = t2 * t;

    for (i = 0; i < 3; i++) {          /* emitted as three unrolled blocks */
        float a0 = (p3[i] - p1[i]) - (p2[i] - p0[i]);
        float a1 = (p2[i] - p0[i]) - a0;
        float a2 = p1[i] - p2[i];

        out[i] = a0 * t3 + a1 * t2 + a2 * t + p0[i];
    }
    out[3] = 0.0f;
}
